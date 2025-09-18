#include "drivers.h"
#include "kernel.h"
#include "memory.h"

static driver_manager_t driver_mgr;
static device_t devices[MAX_DEVICES];
static driver_t drivers[MAX_DRIVERS];

void init_drivers(void) {
    driver_mgr.device_count = 0;
    driver_mgr.driver_count = 0;
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].active = false;
    }
    
    for (int i = 0; i < MAX_DRIVERS; i++) {
        drivers[i].loaded = false;
    }
    
    init_pci_bus();
    init_usb_bus();
    
    load_core_drivers();
    scan_hardware();
    init_hardware_devices();
}

void load_core_drivers(void) {
    load_keyboard_driver();
    load_mouse_driver();
    load_display_driver();
    load_storage_driver();
    load_network_driver();
    load_audio_driver();
    load_usb_driver();
    load_bluetooth_driver();
}

void load_keyboard_driver(void) {
    driver_t* driver = &drivers[driver_mgr.driver_count++];
    driver->id = DRIVER_KEYBOARD;
    driver->type = DEVICE_INPUT;
    driver->version = 0x0100;
    driver->loaded = true;
    
    driver->init = keyboard_init;
    driver->cleanup = keyboard_cleanup;
    driver->read = keyboard_read;
    driver->write = keyboard_write;
    driver->ioctl = keyboard_ioctl;
    
    strcpy(driver->name, "PS/2 Keyboard Driver");
    strcpy(driver->vendor, "Don Pedrick College OS");
}

void load_mouse_driver(void) {
    driver_t* driver = &drivers[driver_mgr.driver_count++];
    driver->id = DRIVER_MOUSE;
    driver->type = DEVICE_INPUT;
    driver->version = 0x0100;
    driver->loaded = true;
    
    driver->init = mouse_init;
    driver->cleanup = mouse_cleanup;
    driver->read = mouse_read;
    driver->write = mouse_write;
    driver->ioctl = mouse_ioctl;
    
    strcpy(driver->name, "PS/2 Mouse Driver");
    strcpy(driver->vendor, "Don Pedrick College OS");
}

void load_display_driver(void) {
    driver_t* driver = &drivers[driver_mgr.driver_count++];
    driver->id = DRIVER_DISPLAY;
    driver->type = DEVICE_DISPLAY;
    driver->version = 0x0100;
    driver->loaded = true;
    
    driver->init = display_init;
    driver->cleanup = display_cleanup;
    driver->read = display_read;
    driver->write = display_write;
    driver->ioctl = display_ioctl;
    
    strcpy(driver->name, "Universal Display Driver");
    strcpy(driver->vendor, "Don Pedrick College OS");
}

void load_storage_driver(void) {
    driver_t* driver = &drivers[driver_mgr.driver_count++];
    driver->id = DRIVER_STORAGE;
    driver->type = DEVICE_STORAGE;
    driver->version = 0x0100;
    driver->loaded = true;
    
    driver->init = storage_init;
    driver->cleanup = storage_cleanup;
    driver->read = storage_read;
    driver->write = storage_write;
    driver->ioctl = storage_ioctl;
    
    strcpy(driver->name, "AHCI/NVMe Storage Driver");
    strcpy(driver->vendor, "Don Pedrick College OS");
}

void load_network_driver(void) {
    driver_t* driver = &drivers[driver_mgr.driver_count++];
    driver->id = DRIVER_NETWORK;
    driver->type = DEVICE_NETWORK;
    driver->version = 0x0100;
    driver->loaded = true;
    
    driver->init = network_init;
    driver->cleanup = network_cleanup;
    driver->read = network_read;
    driver->write = network_write;
    driver->ioctl = network_ioctl;
    
    strcpy(driver->name, "Universal Network Driver");
    strcpy(driver->vendor, "Don Pedrick College OS");
}

void scan_hardware(void) {
    scan_pci_devices();
    scan_usb_devices();
    scan_acpi_devices();
    detect_cpu_features();
    detect_memory_configuration();
}

void scan_pci_devices(void) {
    for (uint32_t bus = 0; bus < 256; bus++) {
        for (uint32_t slot = 0; slot < 32; slot++) {
            for (uint32_t func = 0; func < 8; func++) {
                uint32_t vendor = pci_read_config(bus, slot, func, 0) & 0xFFFF;
                if (vendor == 0xFFFF) continue;
                
                uint32_t device_id = pci_read_config(bus, slot, func, 0) >> 16;
                uint32_t class_code = pci_read_config(bus, slot, func, 8) >> 8;
                
                register_pci_device(bus, slot, func, vendor, device_id, class_code);
            }
        }
    }
}

void register_pci_device(uint32_t bus, uint32_t slot, uint32_t func, 
                        uint32_t vendor, uint32_t device_id, uint32_t class_code) {
    if (driver_mgr.device_count >= MAX_DEVICES) return;
    
    device_t* dev = &devices[driver_mgr.device_count++];
    dev->id = generate_device_id();
    dev->type = classify_pci_device(class_code);
    dev->vendor_id = vendor;
    dev->device_id = device_id;
    dev->bus_type = BUS_PCI;
    dev->active = true;
    dev->initialized = false;
    
    dev->pci_info.bus = bus;
    dev->pci_info.slot = slot;
    dev->pci_info.function = func;
    dev->pci_info.class_code = class_code;
    
    bind_driver_to_device(dev);
}

device_type_t classify_pci_device(uint32_t class_code) {
    uint8_t base_class = (class_code >> 16) & 0xFF;
    uint8_t sub_class = (class_code >> 8) & 0xFF;
    
    switch (base_class) {
        case 0x01: return DEVICE_STORAGE;
        case 0x02: return DEVICE_NETWORK;
        case 0x03: return DEVICE_DISPLAY;
        case 0x04: return DEVICE_AUDIO;
        case 0x0C:
            if (sub_class == 0x03) return DEVICE_USB;
            break;
        default:
            return DEVICE_UNKNOWN;
    }
    return DEVICE_UNKNOWN;
}

void bind_driver_to_device(device_t* device) {
    for (int i = 0; i < driver_mgr.driver_count; i++) {
        driver_t* driver = &drivers[i];
        if (!driver->loaded) continue;
        if (driver->type != device->type) continue;
        
        if (driver_supports_device(driver, device)) {
            device->driver = driver;
            initialize_device(device);
            break;
        }
    }
}

bool driver_supports_device(driver_t* driver, device_t* device) {
    switch (driver->type) {
        case DEVICE_STORAGE:
            return (device->pci_info.class_code >> 16) == 0x01;
        case DEVICE_NETWORK:
            return (device->pci_info.class_code >> 16) == 0x02;
        case DEVICE_DISPLAY:
            return (device->pci_info.class_code >> 16) == 0x03;
        case DEVICE_AUDIO:
            return (device->pci_info.class_code >> 16) == 0x04;
        case DEVICE_USB:
            return (device->pci_info.class_code >> 8) == 0x0C03;
        default:
            return false;
    }
}

void initialize_device(device_t* device) {
    if (!device->driver || device->initialized) return;
    
    int result = device->driver->init(device);
    if (result == 0) {
        device->initialized = true;
        printf("Device %d initialized successfully\n", device->id);
    } else {
        printf("Failed to initialize device %d\n", device->id);
    }
}

uint32_t pci_read_config(uint32_t bus, uint32_t slot, uint32_t func, uint32_t offset) {
    uint32_t address = (bus << 16) | (slot << 11) | (func << 8) | (offset & 0xFC) | 0x80000000;
    
    outl(0xCF8, address);
    return inl(0xCFC);
}

void pci_write_config(uint32_t bus, uint32_t slot, uint32_t func, uint32_t offset, uint32_t value) {
    uint32_t address = (bus << 16) | (slot << 11) | (func << 8) | (offset & 0xFC) | 0x80000000;
    
    outl(0xCF8, address);
    outl(0xCFC, value);
}

int keyboard_init(device_t* device) {
    setup_keyboard_interrupt();
    flush_keyboard_buffer();
    enable_keyboard();
    return 0;
}

int mouse_init(device_t* device) {
    setup_mouse_interrupt();
    flush_mouse_buffer();
    enable_mouse();
    return 0;
}

int display_init(device_t* device) {
    setup_framebuffer(device);
    enable_hardware_acceleration(device);
    configure_display_modes(device);
    return 0;
}

int storage_init(device_t* device) {
    identify_storage_device(device);
    setup_dma_channels(device);
    configure_ahci_controller(device);
    return 0;
}

int network_init(device_t* device) {
    reset_network_controller(device);
    configure_mac_address(device);
    setup_receive_buffers(device);
    enable_network_interrupts(device);
    return 0;
}

device_t* get_device_by_id(uint32_t device_id) {
    for (int i = 0; i < driver_mgr.device_count; i++) {
        if (devices[i].id == device_id && devices[i].active) {
            return &devices[i];
        }
    }
    return NULL;
}

driver_t* get_driver_by_id(uint32_t driver_id) {
    for (int i = 0; i < driver_mgr.driver_count; i++) {
        if (drivers[i].id == driver_id && drivers[i].loaded) {
            return &drivers[i];
        }
    }
    return NULL;
}

int device_read(uint32_t device_id, void* buffer, uint32_t size, uint32_t offset) {
    device_t* device = get_device_by_id(device_id);
    if (!device || !device->driver || !device->driver->read) return -1;
    
    return device->driver->read(device, buffer, size, offset);
}

int device_write(uint32_t device_id, const void* buffer, uint32_t size, uint32_t offset) {
    device_t* device = get_device_by_id(device_id);
    if (!device || !device->driver || !device->driver->write) return -1;
    
    return device->driver->write(device, buffer, size, offset);
}

int device_ioctl(uint32_t device_id, uint32_t command, void* data) {
    device_t* device = get_device_by_id(device_id);
    if (!device || !device->driver || !device->driver->ioctl) return -1;
    
    return device->driver->ioctl(device, command, data);
}
#ifndef DRIVERS_H
#define DRIVERS_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_DEVICES 256
#define MAX_DRIVERS 64

#define DRIVER_KEYBOARD 1
#define DRIVER_MOUSE 2
#define DRIVER_DISPLAY 3
#define DRIVER_STORAGE 4
#define DRIVER_NETWORK 5
#define DRIVER_AUDIO 6
#define DRIVER_USB 7
#define DRIVER_BLUETOOTH 8

typedef enum {
    DEVICE_UNKNOWN = 0,
    DEVICE_INPUT = 1,
    DEVICE_STORAGE = 2,
    DEVICE_NETWORK = 3,
    DEVICE_DISPLAY = 4,
    DEVICE_AUDIO = 5,
    DEVICE_USB = 6,
    DEVICE_BLUETOOTH = 7
} device_type_t;

typedef enum {
    BUS_PCI = 0,
    BUS_USB = 1,
    BUS_ACPI = 2,
    BUS_PLATFORM = 3
} bus_type_t;

typedef struct device device_t;
typedef struct driver driver_t;

typedef struct {
    uint32_t bus;
    uint32_t slot;
    uint32_t function;
    uint32_t class_code;
    uint32_t bar[6];
    uint8_t irq;
} pci_device_info_t;

typedef struct {
    uint32_t port;
    uint32_t hub_port;
    uint16_t vendor_id;
    uint16_t product_id;
    uint8_t device_class;
    uint8_t device_subclass;
} usb_device_info_t;

struct device {
    uint32_t id;
    device_type_t type;
    bus_type_t bus_type;
    uint32_t vendor_id;
    uint32_t device_id;
    char name[64];
    bool active;
    bool initialized;
    
    driver_t* driver;
    
    union {
        pci_device_info_t pci_info;
        usb_device_info_t usb_info;
    };
    
    void* private_data;
    uint32_t io_base;
    uint32_t mem_base;
    uint32_t mem_size;
    uint8_t irq_line;
};

struct driver {
    uint32_t id;
    device_type_t type;
    char name[64];
    char vendor[64];
    uint32_t version;
    bool loaded;
    
    int (*init)(device_t* device);
    void (*cleanup)(device_t* device);
    int (*read)(device_t* device, void* buffer, uint32_t size, uint32_t offset);
    int (*write)(device_t* device, const void* buffer, uint32_t size, uint32_t offset);
    int (*ioctl)(device_t* device, uint32_t command, void* data);
    
    void (*interrupt_handler)(device_t* device);
    
    void* private_data;
};

typedef struct {
    uint32_t device_count;
    uint32_t driver_count;
    device_t* devices;
    driver_t* drivers;
} driver_manager_t;

void init_drivers(void);
void load_core_drivers(void);

void load_keyboard_driver(void);
void load_mouse_driver(void);
void load_display_driver(void);
void load_storage_driver(void);
void load_network_driver(void);
void load_audio_driver(void);
void load_usb_driver(void);
void load_bluetooth_driver(void);

void scan_hardware(void);
void scan_pci_devices(void);
void scan_usb_devices(void);
void scan_acpi_devices(void);
void detect_cpu_features(void);
void detect_memory_configuration(void);

void register_pci_device(uint32_t bus, uint32_t slot, uint32_t func, 
                        uint32_t vendor, uint32_t device_id, uint32_t class_code);
void register_usb_device(uint32_t port, uint16_t vendor_id, uint16_t product_id);

device_type_t classify_pci_device(uint32_t class_code);
void bind_driver_to_device(device_t* device);
bool driver_supports_device(driver_t* driver, device_t* device);
void initialize_device(device_t* device);

uint32_t pci_read_config(uint32_t bus, uint32_t slot, uint32_t func, uint32_t offset);
void pci_write_config(uint32_t bus, uint32_t slot, uint32_t func, uint32_t offset, uint32_t value);

int keyboard_init(device_t* device);
int keyboard_cleanup(device_t* device);
int keyboard_read(device_t* device, void* buffer, uint32_t size, uint32_t offset);
int keyboard_write(device_t* device, const void* buffer, uint32_t size, uint32_t offset);
int keyboard_ioctl(device_t* device, uint32_t command, void* data);

int mouse_init(device_t* device);
int mouse_cleanup(device_t* device);
int mouse_read(device_t* device, void* buffer, uint32_t size, uint32_t offset);
int mouse_write(device_t* device, const void* buffer, uint32_t size, uint32_t offset);
int mouse_ioctl(device_t* device, uint32_t command, void* data);

int display_init(device_t* device);
int display_cleanup(device_t* device);
int display_read(device_t* device, void* buffer, uint32_t size, uint32_t offset);
int display_write(device_t* device, const void* buffer, uint32_t size, uint32_t offset);
int display_ioctl(device_t* device, uint32_t command, void* data);

int storage_init(device_t* device);
int storage_cleanup(device_t* device);
int storage_read(device_t* device, void* buffer, uint32_t size, uint32_t offset);
int storage_write(device_t* device, const void* buffer, uint32_t size, uint32_t offset);
int storage_ioctl(device_t* device, uint32_t command, void* data);

int network_init(device_t* device);
int network_cleanup(device_t* device);
int network_read(device_t* device, void* buffer, uint32_t size, uint32_t offset);
int network_write(device_t* device, const void* buffer, uint32_t size, uint32_t offset);
int network_ioctl(device_t* device, uint32_t command, void* data);

device_t* get_device_by_id(uint32_t device_id);
driver_t* get_driver_by_id(uint32_t driver_id);

int device_read(uint32_t device_id, void* buffer, uint32_t size, uint32_t offset);
int device_write(uint32_t device_id, const void* buffer, uint32_t size, uint32_t offset);
int device_ioctl(uint32_t device_id, uint32_t command, void* data);

uint32_t generate_device_id(void);

void init_pci_bus(void);
void init_usb_bus(void);
void init_hardware_devices(void);

void setup_keyboard_interrupt(void);
void flush_keyboard_buffer(void);
void enable_keyboard(void);

void setup_mouse_interrupt(void);
void flush_mouse_buffer(void);
void enable_mouse(void);

void setup_framebuffer(device_t* device);
void enable_hardware_acceleration(device_t* device);
void configure_display_modes(device_t* device);

void identify_storage_device(device_t* device);
void setup_dma_channels(device_t* device);
void configure_ahci_controller(device_t* device);

void reset_network_controller(device_t* device);
void configure_mac_address(device_t* device);
void setup_receive_buffers(device_t* device);
void enable_network_interrupts(device_t* device);

uint8_t inb(uint16_t port);
void outb(uint16_t port, uint8_t value);
uint16_t inw(uint16_t port);
void outw(uint16_t port, uint16_t value);
uint32_t inl(uint16_t port);
void outl(uint16_t port, uint32_t value);

void strcpy(char* dest, const char* src);

#endif
#include "bluetooth_stack.h"
#include "kernel.h"
#include "memory.h"
#include "network.h"
#include "security.h"
#include "power_management.h"

static bluetooth_stack_t bt_stack;
static bluetooth_controller_t bt_controllers[MAX_BT_CONTROLLERS];
static bluetooth_device_t bt_devices[MAX_BT_DEVICES];
static bluetooth_connection_t bt_connections[MAX_BT_CONNECTIONS];
static hci_command_queue_t hci_queue;
static uint32_t controller_count = 0;
static uint32_t device_count = 0;
static uint32_t connection_count = 0;

void init_bluetooth_stack(void) {
    memset(&bt_stack, 0, sizeof(bluetooth_stack_t));
    memset(bt_controllers, 0, sizeof(bt_controllers));
    memset(bt_devices, 0, sizeof(bt_devices));
    memset(bt_connections, 0, sizeof(bt_connections));
    memset(&hci_queue, 0, sizeof(hci_command_queue_t));
    
    bt_stack.version_major = 5;
    bt_stack.version_minor = 3;
    bt_stack.stack_version = 1;
    bt_stack.initialized = true;
    
    strcpy(bt_stack.system_name, "Don Pedrick Bluetooth Stack");
    
    detect_bluetooth_controllers();
    initialize_hci_layer();
    initialize_l2cap_layer();
    initialize_rfcomm_layer();
    initialize_sdp_layer();
    setup_security_manager();
    initialize_le_features();
    start_bluetooth_threads();
    
    printf("Don Pedrick College OS - Bluetooth 5.3 Stack v%d.%d.%d initialized\n", 
           bt_stack.version_major, bt_stack.version_minor, bt_stack.stack_version);
    printf("Developed by Dineth Nethsara | Support: +94741566800\n");
    printf("Advanced Bluetooth Low Energy and Classic support enabled\n");
}

void detect_bluetooth_controllers(void) {
    for (uint32_t bus = 0; bus < 256; bus++) {
        for (uint32_t slot = 0; slot < 32; slot++) {
            for (uint32_t func = 0; func < 8; func++) {
                uint32_t class_code = pci_read_config(bus, slot, func, 8) >> 8;
                
                if ((class_code >> 8) == 0x0C && (class_code & 0xFF) == 0x80) {
                    create_bluetooth_controller(bus, slot, func);
                }
            }
        }
    }
    
    scan_usb_bluetooth_devices();
    scan_uart_bluetooth_devices();
    
    printf("Detected %d Bluetooth controller(s)\n", controller_count);
}

void create_bluetooth_controller(uint32_t bus, uint32_t slot, uint32_t func) {
    if (controller_count >= MAX_BT_CONTROLLERS) return;
    
    bluetooth_controller_t* controller = &bt_controllers[controller_count];
    
    controller->id = controller_count;
    controller->bus = bus;
    controller->slot = slot;
    controller->function = func;
    
    controller->vendor_id = pci_read_config(bus, slot, func, 0) & 0xFFFF;
    controller->device_id = pci_read_config(bus, slot, func, 0) >> 16;
    
    controller->type = classify_bluetooth_controller(controller->vendor_id, controller->device_id);
    controller->state = BT_CONTROLLER_DETECTED;
    
    if (initialize_bluetooth_controller(controller) == 0) {
        controller->state = BT_CONTROLLER_READY;
        controller_count++;
        
        printf("Bluetooth controller initialized: %s (ID: %d)\n", 
               get_controller_name(controller), controller->id);
    }
}

int initialize_bluetooth_controller(bluetooth_controller_t* controller) {
    if (reset_bluetooth_controller(controller) != 0) {
        return -1;
    }
    
    if (load_bluetooth_firmware(controller) != 0) {
        return -1;
    }
    
    if (configure_controller_features(controller) != 0) {
        return -1;
    }
    
    setup_controller_interrupts(controller);
    enable_controller_power_management(controller);
    
    read_controller_info(controller);
    setup_advertising_parameters(controller);
    setup_scan_parameters(controller);
    
    controller->max_connections = get_max_connections(controller);
    controller->supported_features = read_supported_features(controller);
    
    return 0;
}

void initialize_hci_layer(void) {
    hci_queue.head = 0;
    hci_queue.tail = 0;
    hci_queue.count = 0;
    
    create_kernel_thread(hci_command_thread, NULL, "hci_cmd");
    create_kernel_thread(hci_event_thread, NULL, "hci_event");
    create_kernel_thread(hci_acl_thread, NULL, "hci_acl");
    
    printf("HCI layer initialized\n");
}

void initialize_l2cap_layer(void) {
    memset(&bt_stack.l2cap, 0, sizeof(l2cap_manager_t));
    
    bt_stack.l2cap.next_cid = L2CAP_DYNAMIC_CID_START;
    bt_stack.l2cap.next_identifier = 1;
    
    register_l2cap_service(L2CAP_PSM_SDP, handle_sdp_connection);
    register_l2cap_service(L2CAP_PSM_RFCOMM, handle_rfcomm_connection);
    register_l2cap_service(L2CAP_PSM_HID_CONTROL, handle_hid_control);
    register_l2cap_service(L2CAP_PSM_HID_INTERRUPT, handle_hid_interrupt);
    
    printf("L2CAP layer initialized\n");
}

void initialize_rfcomm_layer(void) {
    memset(&bt_stack.rfcomm, 0, sizeof(rfcomm_manager_t));
    
    bt_stack.rfcomm.next_dlci = RFCOMM_DLCI_START;
    
    printf("RFCOMM layer initialized\n");
}

void initialize_sdp_layer(void) {
    memset(&bt_stack.sdp, 0, sizeof(sdp_manager_t));
    
    bt_stack.sdp.next_transaction_id = 1;
    bt_stack.sdp.next_service_handle = 0x10000;
    
    register_system_sdp_services();
    
    printf("SDP layer initialized\n");
}

void setup_security_manager(void) {
    memset(&bt_stack.security, 0, sizeof(bt_security_manager_t));
    
    bt_stack.security.io_capability = BT_IO_CAPABILITY_DISPLAY_YES_NO;
    bt_stack.security.oob_data_present = false;
    bt_stack.security.mitm_protection = true;
    bt_stack.security.secure_connections = true;
    
    generate_local_keys();
    setup_pairing_database();
    
    printf("Security Manager initialized\n");
}

void initialize_le_features(void) {
    memset(&bt_stack.le, 0, sizeof(le_manager_t));
    
    bt_stack.le.advertising_enabled = false;
    bt_stack.le.scanning_enabled = false;
    bt_stack.le.max_connections = MAX_LE_CONNECTIONS;
    
    setup_le_advertising_data();
    setup_le_scan_response_data();
    
    printf("Bluetooth Low Energy features initialized\n");
}

void start_bluetooth_threads(void) {
    create_kernel_thread(bluetooth_main_thread, NULL, "bluetooth_main");
    create_kernel_thread(device_discovery_thread, NULL, "bt_discovery");
    create_kernel_thread(connection_manager_thread, NULL, "bt_conn_mgr");
    create_kernel_thread(le_advertising_thread, NULL, "le_adv");
    create_kernel_thread(le_scanning_thread, NULL, "le_scan");
    
    bt_stack.threads_active = true;
}

void bluetooth_main_thread(void* arg) {
    while (bt_stack.threads_active) {
        process_pending_connections();
        handle_disconnection_timeouts();
        update_device_database();
        manage_power_states();
        
        sleep(1000);
    }
}

void hci_command_thread(void* arg) {
    while (bt_stack.threads_active) {
        if (hci_queue.count > 0) {
            hci_command_t* cmd = dequeue_hci_command();
            
            if (cmd) {
                send_hci_command_to_controller(cmd);
                wait_for_command_complete(cmd);
                handle_command_response(cmd);
                
                kfree(cmd);
            }
        } else {
            sleep(10);
        }
    }
}

void hci_event_thread(void* arg) {
    while (bt_stack.threads_active) {
        for (uint32_t i = 0; i < controller_count; i++) {
            bluetooth_controller_t* controller = &bt_controllers[i];
            
            if (controller->state == BT_CONTROLLER_READY) {
                hci_event_t* event = read_hci_event(controller);
                
                if (event) {
                    process_hci_event(event);
                    kfree(event);
                }
            }
        }
        
        sleep(1);
    }
}

int bluetooth_enable_controller(uint32_t controller_id) {
    if (controller_id >= controller_count) {
        return -1;
    }
    
    bluetooth_controller_t* controller = &bt_controllers[controller_id];
    
    if (controller->state != BT_CONTROLLER_READY) {
        return -1;
    }
    
    hci_command_t* cmd = create_hci_command(HCI_RESET, 0, NULL);
    queue_hci_command(cmd);
    
    cmd = create_hci_command(HCI_READ_LOCAL_VERSION_INFO, 0, NULL);
    queue_hci_command(cmd);
    
    cmd = create_hci_command(HCI_READ_BD_ADDR, 0, NULL);
    queue_hci_command(cmd);
    
    uint8_t scan_enable = 0x03;
    cmd = create_hci_command(HCI_WRITE_SCAN_ENABLE, 1, &scan_enable);
    queue_hci_command(cmd);
    
    controller->state = BT_CONTROLLER_ENABLED;
    
    printf("Bluetooth controller %d enabled\n", controller_id);
    return 0;
}

int bluetooth_start_discovery(void) {
    if (controller_count == 0) {
        printf("No Bluetooth controllers available\n");
        return -1;
    }
    
    bluetooth_controller_t* controller = &bt_controllers[0];
    
    if (controller->state != BT_CONTROLLER_ENABLED) {
        printf("Bluetooth controller not enabled\n");
        return -1;
    }
    
    uint8_t inquiry_params[] = {
        0x33, 0x8B, 0x9E,
        0x08,
        0x00
    };
    
    hci_command_t* cmd = create_hci_command(HCI_INQUIRY, 5, inquiry_params);
    queue_hci_command(cmd);
    
    bt_stack.discovery_active = true;
    
    printf("Bluetooth device discovery started\n");
    return 0;
}

int bluetooth_connect_device(bt_address_t* addr) {
    if (connection_count >= MAX_BT_CONNECTIONS) {
        printf("Maximum connections reached\n");
        return -1;
    }
    
    bluetooth_device_t* device = find_device_by_address(addr);
    if (!device) {
        printf("Device not found in database\n");
        return -1;
    }
    
    bluetooth_connection_t* conn = create_new_connection();
    if (!conn) {
        return -1;
    }
    
    memcpy(&conn->remote_addr, addr, sizeof(bt_address_t));
    conn->state = BT_CONN_CONNECTING;
    conn->connection_handle = 0xFFFF;
    
    uint8_t connect_params[13];
    memcpy(connect_params, addr->addr, 6);
    
    connect_params[6] = 0x18;
    connect_params[7] = 0xCC;
    connect_params[8] = 0x01;
    connect_params[9] = 0x00;
    connect_params[10] = 0x00;
    connect_params[11] = 0x00;
    connect_params[12] = 0x01;
    
    hci_command_t* cmd = create_hci_command(HCI_CREATE_CONNECTION, 13, connect_params);
    queue_hci_command(cmd);
    
    printf("Connecting to device %02x:%02x:%02x:%02x:%02x:%02x\n",
           addr->addr[5], addr->addr[4], addr->addr[3],
           addr->addr[2], addr->addr[1], addr->addr[0]);
    
    return 0;
}

int bluetooth_le_start_advertising(void) {
    if (controller_count == 0) {
        return -1;
    }
    
    bluetooth_controller_t* controller = &bt_controllers[0];
    
    if (!(controller->supported_features & BT_FEATURE_LE)) {
        printf("LE not supported by controller\n");
        return -1;
    }
    
    uint8_t adv_params[] = {
        0x00, 0x08,
        0x00, 0x08,
        0x00,
        0x00,
        0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x07,
        0x00
    };
    
    hci_command_t* cmd = create_hci_command(HCI_LE_SET_ADVERTISING_PARAMETERS, 15, adv_params);
    queue_hci_command(cmd);
    
    uint8_t adv_enable = 0x01;
    cmd = create_hci_command(HCI_LE_SET_ADVERTISE_ENABLE, 1, &adv_enable);
    queue_hci_command(cmd);
    
    bt_stack.le.advertising_enabled = true;
    
    printf("LE advertising started\n");
    return 0;
}

int bluetooth_le_start_scanning(void) {
    if (controller_count == 0) {
        return -1;
    }
    
    bluetooth_controller_t* controller = &bt_controllers[0];
    
    if (!(controller->supported_features & BT_FEATURE_LE)) {
        printf("LE not supported by controller\n");
        return -1;
    }
    
    uint8_t scan_params[] = {
        0x01,
        0x10, 0x00,
        0x10, 0x00,
        0x00,
        0x00
    };
    
    hci_command_t* cmd = create_hci_command(HCI_LE_SET_SCAN_PARAMETERS, 7, scan_params);
    queue_hci_command(cmd);
    
    uint8_t scan_enable[] = {0x01, 0x00};
    cmd = create_hci_command(HCI_LE_SET_SCAN_ENABLE, 2, scan_enable);
    queue_hci_command(cmd);
    
    bt_stack.le.scanning_enabled = true;
    
    printf("LE scanning started\n");
    return 0;
}

void process_hci_event(hci_event_t* event) {
    switch (event->event_code) {
        case HCI_EVENT_INQUIRY_RESULT:
            handle_inquiry_result(event);
            break;
        case HCI_EVENT_INQUIRY_COMPLETE:
            handle_inquiry_complete(event);
            break;
        case HCI_EVENT_CONNECTION_COMPLETE:
            handle_connection_complete(event);
            break;
        case HCI_EVENT_DISCONNECTION_COMPLETE:
            handle_disconnection_complete(event);
            break;
        case HCI_EVENT_REMOTE_NAME_REQUEST_COMPLETE:
            handle_remote_name_complete(event);
            break;
        case HCI_EVENT_PIN_CODE_REQUEST:
            handle_pin_code_request(event);
            break;
        case HCI_EVENT_LINK_KEY_REQUEST:
            handle_link_key_request(event);
            break;
        case HCI_EVENT_LE_META_EVENT:
            handle_le_meta_event(event);
            break;
        default:
            printf("Unhandled HCI event: 0x%02x\n", event->event_code);
            break;
    }
}

void handle_inquiry_result(hci_event_t* event) {
    uint8_t num_responses = event->parameters[0];
    uint8_t* data = &event->parameters[1];
    
    for (uint32_t i = 0; i < num_responses; i++) {
        bt_address_t addr;
        memcpy(addr.addr, data, 6);
        data += 6;
        
        uint32_t class_of_device = data[0] | (data[1] << 8) | (data[2] << 16);
        data += 3;
        
        uint8_t clock_offset = *data++;
        
        bluetooth_device_t* device = add_discovered_device(&addr, class_of_device);
        if (device) {
            device->clock_offset = clock_offset;
            
            request_remote_name(&addr);
        }
    }
}

void handle_connection_complete(hci_event_t* event) {
    uint8_t status = event->parameters[0];
    uint16_t handle = event->parameters[1] | (event->parameters[2] << 8);
    bt_address_t addr;
    memcpy(addr.addr, &event->parameters[3], 6);
    
    bluetooth_connection_t* conn = find_connection_by_address(&addr);
    if (!conn) {
        return;
    }
    
    if (status == 0) {
        conn->state = BT_CONN_CONNECTED;
        conn->connection_handle = handle;
        
        printf("Connection established with %02x:%02x:%02x:%02x:%02x:%02x (handle: 0x%04x)\n",
               addr.addr[5], addr.addr[4], addr.addr[3],
               addr.addr[2], addr.addr[1], addr.addr[0], handle);
    } else {
        conn->state = BT_CONN_FAILED;
        
        printf("Connection failed with %02x:%02x:%02x:%02x:%02x:%02x (status: 0x%02x)\n",
               addr.addr[5], addr.addr[4], addr.addr[3],
               addr.addr[2], addr.addr[1], addr.addr[0], status);
    }
}

void bluetooth_list_devices(void) {
    printf("Discovered Bluetooth Devices (%d):\n", device_count);
    printf("%-18s %-20s %-10s %-15s\n", "Address", "Name", "Class", "RSSI");
    printf("%-18s %-20s %-10s %-15s\n", "-------", "----", "-----", "----");
    
    for (uint32_t i = 0; i < device_count; i++) {
        bluetooth_device_t* device = &bt_devices[i];
        
        printf("%02x:%02x:%02x:%02x:%02x:%02x %-20s 0x%06x   %d dBm\n",
               device->address.addr[5], device->address.addr[4], device->address.addr[3],
               device->address.addr[2], device->address.addr[1], device->address.addr[0],
               device->name[0] ? device->name : "Unknown",
               device->class_of_device,
               device->rssi);
    }
}

void bluetooth_list_connections(void) {
    printf("Active Bluetooth Connections (%d):\n", connection_count);
    printf("%-6s %-18s %-12s %-8s %-15s\n", "Handle", "Address", "State", "Type", "Quality");
    printf("%-6s %-18s %-12s %-8s %-15s\n", "------", "-------", "-----", "----", "-------");
    
    for (uint32_t i = 0; i < connection_count; i++) {
        bluetooth_connection_t* conn = &bt_connections[i];
        
        if (conn->state != BT_CONN_DISCONNECTED) {
            printf("0x%04x %02x:%02x:%02x:%02x:%02x:%02x %-12s %-8s %d%%\n",
                   conn->connection_handle,
                   conn->remote_addr.addr[5], conn->remote_addr.addr[4], conn->remote_addr.addr[3],
                   conn->remote_addr.addr[2], conn->remote_addr.addr[1], conn->remote_addr.addr[0],
                   bt_connection_state_to_string(conn->state),
                   conn->link_type == BT_LINK_ACL ? "ACL" : "SCO",
                   conn->link_quality);
        }
    }
}

void show_bluetooth_status(void) {
    printf("Don Pedrick College OS - Bluetooth Status\n");
    printf("Developed by Dineth Nethsara | Support: +94741566800\n");
    printf("===========================================\n");
    
    printf("Bluetooth Stack: v%d.%d.%d\n", 
           bt_stack.version_major, bt_stack.version_minor, bt_stack.stack_version);
    
    printf("Controllers: %d\n", controller_count);
    for (uint32_t i = 0; i < controller_count; i++) {
        bluetooth_controller_t* controller = &bt_controllers[i];
        printf("  Controller %d: %s (%s)\n", 
               i, get_controller_name(controller), 
               bt_controller_state_to_string(controller->state));
    }
    
    printf("Discovered Devices: %d\n", device_count);
    printf("Active Connections: %d\n", connection_count);
    
    if (bt_stack.le.advertising_enabled) {
        printf("LE Advertising: Enabled\n");
    }
    
    if (bt_stack.le.scanning_enabled) {
        printf("LE Scanning: Enabled\n");
    }
    
    if (bt_stack.discovery_active) {
        printf("Discovery: Active\n");
    }
}

const char* bt_controller_state_to_string(bt_controller_state_t state) {
    switch (state) {
        case BT_CONTROLLER_DETECTED: return "Detected";
        case BT_CONTROLLER_READY: return "Ready";
        case BT_CONTROLLER_ENABLED: return "Enabled";
        case BT_CONTROLLER_ERROR: return "Error";
        default: return "Unknown";
    }
}

const char* bt_connection_state_to_string(bt_connection_state_t state) {
    switch (state) {
        case BT_CONN_DISCONNECTED: return "Disconnected";
        case BT_CONN_CONNECTING: return "Connecting";
        case BT_CONN_CONNECTED: return "Connected";
        case BT_CONN_FAILED: return "Failed";
        default: return "Unknown";
    }
}

void cleanup_bluetooth_stack(void) {
    bt_stack.threads_active = false;
    
    for (uint32_t i = 0; i < connection_count; i++) {
        if (bt_connections[i].state == BT_CONN_CONNECTED) {
            disconnect_bluetooth_device(bt_connections[i].connection_handle);
        }
    }
    
    for (uint32_t i = 0; i < controller_count; i++) {
        if (bt_controllers[i].state == BT_CONTROLLER_ENABLED) {
            disable_bluetooth_controller(i);
        }
    }
    
    cleanup_security_manager();
    cleanup_sdp_database();
    
    printf("Bluetooth stack cleaned up\n");
}
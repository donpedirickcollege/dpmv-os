#ifndef BLUETOOTH_STACK_H
#define BLUETOOTH_STACK_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_BT_CONTROLLERS 8
#define MAX_BT_DEVICES 1024
#define MAX_BT_CONNECTIONS 32
#define MAX_LE_CONNECTIONS 16
#define MAX_HCI_COMMANDS 256

#define BT_ADDRESS_SIZE 6
#define BT_NAME_SIZE 248
#define BT_PIN_SIZE 16

#define L2CAP_PSM_SDP 0x0001
#define L2CAP_PSM_RFCOMM 0x0003
#define L2CAP_PSM_HID_CONTROL 0x0011
#define L2CAP_PSM_HID_INTERRUPT 0x0013

#define L2CAP_DYNAMIC_CID_START 0x0040
#define RFCOMM_DLCI_START 2

#define BT_FEATURE_LE 0x40000000

typedef enum {
    BT_CONTROLLER_DETECTED,
    BT_CONTROLLER_READY,
    BT_CONTROLLER_ENABLED,
    BT_CONTROLLER_ERROR
} bt_controller_state_t;

typedef enum {
    BT_CONTROLLER_UNKNOWN,
    BT_CONTROLLER_INTEL,
    BT_CONTROLLER_BROADCOM,
    BT_CONTROLLER_QUALCOMM,
    BT_CONTROLLER_REALTEK,
    BT_CONTROLLER_CSR,
    BT_CONTROLLER_MEDIATEK
} bt_controller_type_t;

typedef enum {
    BT_CONN_DISCONNECTED,
    BT_CONN_CONNECTING,
    BT_CONN_CONNECTED,
    BT_CONN_FAILED
} bt_connection_state_t;

typedef enum {
    BT_LINK_ACL,
    BT_LINK_SCO,
    BT_LINK_LE
} bt_link_type_t;

typedef enum {
    BT_IO_CAPABILITY_DISPLAY_ONLY,
    BT_IO_CAPABILITY_DISPLAY_YES_NO,
    BT_IO_CAPABILITY_KEYBOARD_ONLY,
    BT_IO_CAPABILITY_NO_INPUT_OUTPUT,
    BT_IO_CAPABILITY_KEYBOARD_DISPLAY
} bt_io_capability_t;

typedef struct {
    uint8_t addr[BT_ADDRESS_SIZE];
} bt_address_t;

typedef struct {
    uint16_t opcode;
    uint8_t parameter_length;
    uint8_t* parameters;
    uint32_t timeout;
    bool response_received;
    uint8_t status;
} hci_command_t;

typedef struct {
    uint8_t event_code;
    uint8_t parameter_length;
    uint8_t parameters[255];
} hci_event_t;

typedef struct {
    hci_command_t* commands[MAX_HCI_COMMANDS];
    uint32_t head;
    uint32_t tail;
    uint32_t count;
} hci_command_queue_t;

typedef struct {
    uint32_t id;
    uint32_t bus;
    uint32_t slot;
    uint32_t function;
    
    uint16_t vendor_id;
    uint16_t device_id;
    bt_controller_type_t type;
    bt_controller_state_t state;
    
    bt_address_t local_address;
    char local_name[BT_NAME_SIZE];
    
    uint32_t max_connections;
    uint64_t supported_features;
    
    uint8_t hci_version;
    uint16_t hci_revision;
    uint8_t lmp_version;
    uint16_t lmp_subversion;
    uint16_t manufacturer;
    
    bool power_management_enabled;
    uint32_t power_state;
} bluetooth_controller_t;

typedef struct {
    bt_address_t address;
    char name[BT_NAME_SIZE];
    uint32_t class_of_device;
    int8_t rssi;
    uint8_t clock_offset;
    uint64_t last_seen;
    
    bool paired;
    bool trusted;
    bool connected;
    
    uint8_t link_key[16];
    bool link_key_valid;
    
    uint32_t supported_features;
    uint8_t* extended_features;
} bluetooth_device_t;

typedef struct {
    bt_address_t remote_addr;
    uint16_t connection_handle;
    bt_connection_state_t state;
    bt_link_type_t link_type;
    
    uint64_t creation_time;
    uint64_t last_activity;
    
    uint32_t bytes_sent;
    uint32_t bytes_received;
    uint32_t packets_sent;
    uint32_t packets_received;
    
    uint8_t link_quality;
    int8_t rssi;
    
    bool encryption_enabled;
    bool authentication_enabled;
} bluetooth_connection_t;

typedef struct {
    uint16_t local_cid;
    uint16_t remote_cid;
    uint16_t psm;
    uint16_t connection_handle;
    
    bool connected;
    uint16_t mtu;
    uint16_t flush_timeout;
    
    void (*data_callback)(uint8_t* data, uint16_t length);
} l2cap_channel_t;

typedef struct {
    l2cap_channel_t channels[32];
    uint32_t channel_count;
    uint16_t next_cid;
    uint8_t next_identifier;
    
    void (*service_handlers[256])(l2cap_channel_t* channel);
} l2cap_manager_t;

typedef struct {
    uint8_t dlci;
    uint16_t connection_handle;
    bool connected;
    uint16_t mtu;
    
    void (*data_callback)(uint8_t* data, uint16_t length);
} rfcomm_channel_t;

typedef struct {
    rfcomm_channel_t channels[32];
    uint32_t channel_count;
    uint8_t next_dlci;
} rfcomm_manager_t;

typedef struct {
    uint32_t service_handle;
    uint8_t* service_record;
    uint16_t record_length;
} sdp_service_t;

typedef struct {
    sdp_service_t services[64];
    uint32_t service_count;
    uint16_t next_transaction_id;
    uint32_t next_service_handle;
} sdp_manager_t;

typedef struct {
    bt_io_capability_t io_capability;
    bool oob_data_present;
    bool mitm_protection;
    bool secure_connections;
    
    uint8_t local_ltk[16];
    uint8_t local_irk[16];
    uint8_t local_csrk[16];
    
    bluetooth_device_t* paired_devices[64];
    uint32_t paired_device_count;
} bt_security_manager_t;

typedef struct {
    bool advertising_enabled;
    bool scanning_enabled;
    uint32_t max_connections;
    
    uint8_t advertising_data[31];
    uint8_t advertising_data_length;
    uint8_t scan_response_data[31];
    uint8_t scan_response_data_length;
    
    uint16_t advertising_interval_min;
    uint16_t advertising_interval_max;
    uint8_t advertising_type;
    
    uint16_t scan_interval;
    uint16_t scan_window;
    uint8_t scan_type;
} le_manager_t;

typedef struct {
    char system_name[64];
    uint8_t version_major;
    uint8_t version_minor;
    uint8_t stack_version;
    bool initialized;
    bool threads_active;
    
    bool discovery_active;
    uint32_t discovery_timeout;
    
    l2cap_manager_t l2cap;
    rfcomm_manager_t rfcomm;
    sdp_manager_t sdp;
    bt_security_manager_t security;
    le_manager_t le;
} bluetooth_stack_t;

void init_bluetooth_stack(void);
void cleanup_bluetooth_stack(void);

void detect_bluetooth_controllers(void);
void create_bluetooth_controller(uint32_t bus, uint32_t slot, uint32_t func);
int initialize_bluetooth_controller(bluetooth_controller_t* controller);
void scan_usb_bluetooth_devices(void);
void scan_uart_bluetooth_devices(void);

bt_controller_type_t classify_bluetooth_controller(uint16_t vendor_id, uint16_t device_id);
const char* get_controller_name(bluetooth_controller_t* controller);
int reset_bluetooth_controller(bluetooth_controller_t* controller);
int load_bluetooth_firmware(bluetooth_controller_t* controller);
int configure_controller_features(bluetooth_controller_t* controller);
void setup_controller_interrupts(bluetooth_controller_t* controller);
void enable_controller_power_management(bluetooth_controller_t* controller);

void read_controller_info(bluetooth_controller_t* controller);
void setup_advertising_parameters(bluetooth_controller_t* controller);
void setup_scan_parameters(bluetooth_controller_t* controller);
uint32_t get_max_connections(bluetooth_controller_t* controller);
uint64_t read_supported_features(bluetooth_controller_t* controller);

void initialize_hci_layer(void);
void initialize_l2cap_layer(void);
void initialize_rfcomm_layer(void);
void initialize_sdp_layer(void);
void setup_security_manager(void);
void initialize_le_features(void);
void start_bluetooth_threads(void);

void bluetooth_main_thread(void* arg);
void hci_command_thread(void* arg);
void hci_event_thread(void* arg);
void hci_acl_thread(void* arg);
void device_discovery_thread(void* arg);
void connection_manager_thread(void* arg);
void le_advertising_thread(void* arg);
void le_scanning_thread(void* arg);

hci_command_t* create_hci_command(uint16_t opcode, uint8_t param_len, uint8_t* params);
void queue_hci_command(hci_command_t* command);
hci_command_t* dequeue_hci_command(void);
void send_hci_command_to_controller(hci_command_t* command);
void wait_for_command_complete(hci_command_t* command);
void handle_command_response(hci_command_t* command);

hci_event_t* read_hci_event(bluetooth_controller_t* controller);
void process_hci_event(hci_event_t* event);

void handle_inquiry_result(hci_event_t* event);
void handle_inquiry_complete(hci_event_t* event);
void handle_connection_complete(hci_event_t* event);
void handle_disconnection_complete(hci_event_t* event);
void handle_remote_name_complete(hci_event_t* event);
void handle_pin_code_request(hci_event_t* event);
void handle_link_key_request(hci_event_t* event);
void handle_le_meta_event(hci_event_t* event);

int bluetooth_enable_controller(uint32_t controller_id);
int bluetooth_disable_controller(uint32_t controller_id);
int bluetooth_start_discovery(void);
int bluetooth_stop_discovery(void);
int bluetooth_connect_device(bt_address_t* addr);
int bluetooth_disconnect_device(uint16_t connection_handle);

int bluetooth_le_start_advertising(void);
int bluetooth_le_stop_advertising(void);
int bluetooth_le_start_scanning(void);
int bluetooth_le_stop_scanning(void);
int bluetooth_le_connect_device(bt_address_t* addr);

bluetooth_device_t* find_device_by_address(bt_address_t* addr);
bluetooth_device_t* add_discovered_device(bt_address_t* addr, uint32_t class_of_device);
bluetooth_connection_t* create_new_connection(void);
bluetooth_connection_t* find_connection_by_address(bt_address_t* addr);
bluetooth_connection_t* find_connection_by_handle(uint16_t handle);

void request_remote_name(bt_address_t* addr);
void process_pending_connections(void);
void handle_disconnection_timeouts(void);
void update_device_database(void);
void manage_power_states(void);

void register_l2cap_service(uint16_t psm, void (*handler)(l2cap_channel_t*));
void handle_sdp_connection(l2cap_channel_t* channel);
void handle_rfcomm_connection(l2cap_channel_t* channel);
void handle_hid_control(l2cap_channel_t* channel);
void handle_hid_interrupt(l2cap_channel_t* channel);

void register_system_sdp_services(void);
void generate_local_keys(void);
void setup_pairing_database(void);
void setup_le_advertising_data(void);
void setup_le_scan_response_data(void);

void cleanup_security_manager(void);
void cleanup_sdp_database(void);
void disable_bluetooth_controller(uint32_t controller_id);

void bluetooth_list_devices(void);
void bluetooth_list_connections(void);
void show_bluetooth_status(void);

const char* bt_controller_state_to_string(bt_controller_state_t state);
const char* bt_connection_state_to_string(bt_connection_state_t state);

uint32_t pci_read_config(uint32_t bus, uint32_t slot, uint32_t func, uint32_t offset);
uint32_t* create_kernel_thread(void (*func)(void*), void* arg, const char* name);
void sleep(uint32_t milliseconds);
void* kmalloc(size_t size);
void kfree(void* ptr);
uint64_t get_current_timestamp(void);

#define HCI_RESET 0x0C03
#define HCI_READ_LOCAL_VERSION_INFO 0x1001
#define HCI_READ_BD_ADDR 0x1009
#define HCI_WRITE_SCAN_ENABLE 0x0C1A
#define HCI_INQUIRY 0x0401
#define HCI_CREATE_CONNECTION 0x0405
#define HCI_LE_SET_ADVERTISING_PARAMETERS 0x2006
#define HCI_LE_SET_ADVERTISE_ENABLE 0x200A
#define HCI_LE_SET_SCAN_PARAMETERS 0x200B
#define HCI_LE_SET_SCAN_ENABLE 0x200C

#define HCI_EVENT_INQUIRY_RESULT 0x02
#define HCI_EVENT_INQUIRY_COMPLETE 0x01
#define HCI_EVENT_CONNECTION_COMPLETE 0x03
#define HCI_EVENT_DISCONNECTION_COMPLETE 0x05
#define HCI_EVENT_REMOTE_NAME_REQUEST_COMPLETE 0x07
#define HCI_EVENT_PIN_CODE_REQUEST 0x16
#define HCI_EVENT_LINK_KEY_REQUEST 0x17
#define HCI_EVENT_LE_META_EVENT 0x3E

#endif
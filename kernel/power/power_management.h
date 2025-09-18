#ifndef POWER_MANAGEMENT_H
#define POWER_MANAGEMENT_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_CPU_CORES 32
#define MAX_POWER_DEVICES 256
#define MAX_C_STATES 8
#define MAX_P_STATES 16
#define MAX_THERMAL_ZONES 16

#define CPU_THERMAL_CRITICAL 95
#define CPU_THERMAL_HOT 85
#define CPU_THERMAL_WARM 75

typedef enum {
    POWER_POLICY_PERFORMANCE,
    POWER_POLICY_BALANCED,
    POWER_POLICY_POWER_SAVER,
    POWER_POLICY_CUSTOM
} power_policy_t;

typedef enum {
    CPU_STATE_C0,
    CPU_STATE_C1,
    CPU_STATE_C2,
    CPU_STATE_C3,
    CPU_STATE_C6,
    CPU_STATE_C7,
    CPU_STATE_C8,
    CPU_STATE_C10
} cpu_c_state_t;

typedef enum {
    CPU_GOVERNOR_PERFORMANCE,
    CPU_GOVERNOR_ONDEMAND,
    CPU_GOVERNOR_CONSERVATIVE,
    CPU_GOVERNOR_POWERSAVE,
    CPU_GOVERNOR_USERSPACE
} cpu_governor_t;

typedef enum {
    DEVICE_STATE_D0,
    DEVICE_STATE_D1,
    DEVICE_STATE_D2,
    DEVICE_STATE_D3_HOT,
    DEVICE_STATE_D3_COLD
} device_power_state_enum_t;

typedef struct {
    cpu_c_state_t state;
    uint32_t latency;
    uint32_t power;
    char description[64];
} c_state_info_t;

typedef struct {
    uint32_t frequency;
    uint32_t voltage;
    uint32_t power;
} p_state_info_t;

typedef struct {
    uint32_t core_id;
    cpu_c_state_t current_state;
    uint32_t frequency;
    uint32_t min_frequency;
    uint32_t max_frequency;
    uint32_t turbo_frequency;
    uint32_t voltage;
    uint32_t temperature;
    uint32_t load_percentage;
    uint32_t power_consumption;
    
    c_state_info_t c_states[MAX_C_STATES];
    p_state_info_t p_states[MAX_P_STATES];
    uint32_t available_c_states;
    uint32_t available_p_states;
    
    cpu_governor_t governor;
    bool thermal_throttled;
    bool turbo_enabled;
} cpu_power_state_t;

typedef struct device_t device_t;

typedef struct {
    int (*suspend)(device_t* device);
    int (*resume)(device_t* device);
    int (*hibernate)(device_t* device);
    int (*set_power_state)(device_t* device, device_power_state_enum_t state);
    uint32_t (*get_power_consumption)(device_t* device);
    bool (*can_wake_system)(device_t* device);
    bool (*supports_power_down)(device_t* device);
    void (*cleanup)(device_t* device);
} power_device_callbacks_t;

typedef struct {
    device_t* device;
    power_device_callbacks_t* callbacks;
    device_power_state_enum_t current_state;
    uint32_t power_consumption;
    bool can_wake;
    bool can_power_down;
    char name[64];
} device_power_state_t;

typedef struct {
    uint8_t charge_percentage;
    uint32_t time_remaining;
    bool is_charging;
    bool is_present;
    uint32_t capacity_mah;
    uint32_t voltage_mv;
    uint32_t current_ma;
    uint32_t temperature;
    uint32_t cycle_count;
    char manufacturer[32];
    char model[32];
} battery_info_t;

typedef struct {
    uint32_t zone_id;
    uint32_t temperature;
    uint32_t critical_temp;
    uint32_t hot_temp;
    uint32_t passive_temp;
    char type[32];
    bool active;
} thermal_zone_t;

typedef struct {
    bool battery_present;
    bool ac_adapter_present;
    bool monitoring_active;
    
    uint32_t thermal_zones;
    uint32_t battery_level;
    uint32_t battery_time_remaining;
    bool is_charging;
    
    bool cpu_frequency_scaling;
    bool gpu_power_management;
    
    uint32_t screen_timeout;
    uint32_t sleep_timeout;
    uint32_t hibernate_timeout;
    
    power_policy_t current_policy;
} power_manager_t;

typedef struct {
    uint32_t total_power_consumption;
    uint32_t cpu_power_consumption;
    uint32_t gpu_power_consumption;
    uint32_t memory_power_consumption;
    uint32_t storage_power_consumption;
    uint32_t network_power_consumption;
    
    uint32_t battery_level;
    uint32_t estimated_battery_life;
    uint32_t thermal_state;
    power_policy_t current_policy;
} power_statistics_t;

typedef struct {
    uint32_t rsdt_address;
    uint16_t revision;
    char oem_id[6];
} acpi_rsdp_t;

typedef struct {
    char signature[4];
    uint32_t length;
    uint8_t revision;
    uint8_t checksum;
    char oem_id[6];
    char oem_table_id[8];
    uint32_t oem_revision;
    uint32_t creator_id;
    uint32_t creator_revision;
    uint32_t entry_count;
    uint32_t entries[];
} acpi_rsdt_t;

void init_power_management(void);
void cleanup_power_management(void);

void detect_power_capabilities(void);
void initialize_acpi(void);
void setup_power_states(void);
void register_power_callbacks(void);
void start_power_monitor(void);

void setup_cpu_power_states(void);
void setup_device_power_states(void);
void setup_system_power_states(void);
void setup_cpu_c_states(cpu_power_state_t* cpu);
void setup_cpu_p_states(cpu_power_state_t* cpu);

void set_power_policy(power_policy_t policy);
void apply_performance_policy(void);
void apply_balanced_policy(void);
void apply_power_saver_policy(void);
void apply_custom_policy(void);

void register_power_device(device_t* device, power_device_callbacks_t* callbacks);
void set_device_power_state(device_power_state_t* device, device_power_state_enum_t state);

void suspend_to_ram(void);
void suspend_to_disk(void);
void resume_from_suspend(void);
void resume_from_hibernate(void);

void power_monitor_thread(void* arg);
void thermal_monitor_thread(void* arg);
void battery_monitor_thread(void* arg);

void update_cpu_power_states(void);
void update_device_power_states(void);
void decide_cpu_state_transition(cpu_power_state_t* cpu);
void apply_dynamic_power_scaling(void);

void emergency_thermal_shutdown(void);
void trigger_critical_battery_action(void);
void trigger_low_battery_warning(void);

power_statistics_t get_power_statistics(void);

bool detect_battery(void);
bool detect_ac_adapter(void);
uint32_t detect_thermal_zones(void);
bool detect_cpu_scaling(void);
bool detect_gpu_power_mgmt(void);

acpi_rsdp_t* find_acpi_rsdp(void);
void parse_acpi_tables(acpi_rsdt_t* rsdt);
void setup_acpi_gpe_handlers(void);
void enable_acpi_events(void);
void cleanup_acpi(void);

uint32_t get_cpu_count(void);
uint32_t get_cpu_base_frequency(uint32_t core);
uint32_t get_cpu_max_frequency(uint32_t core);
uint32_t get_cpu_min_frequency(uint32_t core);
uint32_t get_cpu_turbo_frequency(uint32_t core);
uint32_t get_current_cpu_frequency(uint32_t core);
uint32_t get_cpu_voltage(uint32_t core);
uint32_t get_current_cpu_voltage(uint32_t core);
uint32_t read_cpu_temperature(uint32_t core);
uint32_t get_cpu_load(uint32_t core);

void set_cpu_frequency(uint32_t core, uint32_t frequency);
void set_cpu_governor(uint32_t core, cpu_governor_t governor);
void set_cpu_frequency_range(uint32_t core, uint32_t min, uint32_t max);
void enable_cpu_throttling(uint32_t core);
void disable_cpu_throttling(uint32_t core);
void enable_aggressive_throttling(uint32_t core);
void apply_thermal_throttling(uint32_t core, uint32_t percentage);
void remove_thermal_throttling(uint32_t core);

void request_cpu_frequency_increase(uint32_t core);
void request_cpu_frequency_decrease(uint32_t core);
void request_cpu_c_state_transition(uint32_t core, cpu_c_state_t state);

bool can_enter_deeper_c_state(cpu_power_state_t* cpu);
cpu_c_state_t get_optimal_c_state(cpu_power_state_t* cpu);

uint32_t calculate_voltage_for_frequency(uint32_t frequency);
uint32_t calculate_power_consumption(uint32_t frequency, uint32_t voltage);
uint32_t calculate_cpu_power_consumption(cpu_power_state_t* cpu);
uint32_t calculate_total_power_consumption(void);
uint32_t calculate_cpu_total_power(void);
uint32_t calculate_gpu_power(void);
uint32_t calculate_memory_power(void);
uint32_t calculate_storage_power(void);
uint32_t calculate_network_power(void);

uint32_t calculate_system_load(void);
uint32_t calculate_thermal_pressure(void);
uint32_t calculate_available_power_budget(void);
uint32_t calculate_thermal_state(void);

void enable_turbo_boost(void);
void disable_turbo_boost(void);
void apply_aggressive_throttling(void);
void balance_cpu_gpu_power_allocation(void);
void optimize_memory_power_states(void);

battery_info_t get_battery_status(void);
void init_battery_monitoring(void);
void optimize_charging_rate(void);
void update_power_profile_based_on_battery(void);

void init_cpu_frequency_scaling(void);
void check_gpu_temperature(void);
void check_system_temperature(void);

void save_system_state(void);
void restore_system_state(void);
void save_cpu_context(void);
void restore_cpu_context(void);
void suspend_device(device_power_state_t* device);
void resume_device(device_power_state_t* device);
void hibernate_device(device_power_state_t* device);

void disable_non_essential_devices(void);
void disable_all_non_essential_devices(void);
void enable_essential_devices(void);

void enter_acpi_s3_state(void);
void enter_acpi_s4_state(void);
void create_hibernate_image(void);
void write_hibernate_signature(void);

void reduce_screen_brightness(uint32_t percentage);
uint32_t measure_device_power(device_t* device);

void notify_policy_change(power_policy_t policy);
void save_critical_data(void);
void schedule_emergency_shutdown(uint32_t delay_ms);

void power_management_timer(void);

#endif
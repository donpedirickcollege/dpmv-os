#ifndef SYSTEM_MONITOR_H
#define SYSTEM_MONITOR_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_MONITORED_PROCESSES 10000
#define MAX_CPU_CORES 128
#define MAX_NETWORK_INTERFACES 64
#define MAX_STORAGE_DEVICES 32
#define MAX_THERMAL_SENSORS 32
#define MAX_ALERTS 64
#define PERFORMANCE_HISTORY_SIZE 1440

typedef enum {
    SYSTEM_HEALTH_GOOD,
    SYSTEM_HEALTH_WARNING,
    SYSTEM_HEALTH_CRITICAL
} system_health_t;

typedef enum {
    ALERT_CPU_USAGE,
    ALERT_MEMORY_USAGE,
    ALERT_DISK_USAGE,
    ALERT_NETWORK_THROUGHPUT,
    ALERT_TEMPERATURE,
    ALERT_LOAD_AVERAGE,
    ALERT_PROCESS_COUNT,
    ALERT_SECURITY_EVENT
} alert_type_t;

typedef enum {
    PROCESS_STATE_RUNNING,
    PROCESS_STATE_SLEEPING,
    PROCESS_STATE_WAITING,
    PROCESS_STATE_ZOMBIE,
    PROCESS_STATE_STOPPED,
    PROCESS_STATE_TRACED
} process_state_t;

typedef struct {
    uint32_t core_id;
    float usage_percent;
    uint64_t user_time;
    uint64_t system_time;
    uint64_t idle_time;
    uint64_t iowait_time;
    uint64_t irq_time;
    uint64_t softirq_time;
    
    uint32_t frequency;
    uint32_t temperature;
    uint32_t voltage;
    
    uint64_t context_switches;
    uint64_t interrupts;
    uint64_t cache_misses;
    uint64_t instructions_retired;
    
    float load_1min;
    float load_5min;
    float load_15min;
} cpu_stats_t;

typedef struct {
    uint64_t total_memory;
    uint64_t used_memory;
    uint64_t free_memory;
    uint64_t available_memory;
    uint64_t cached_memory;
    uint64_t buffered_memory;
    
    uint64_t swap_total;
    uint64_t swap_used;
    uint64_t swap_free;
    
    uint64_t page_faults;
    uint64_t major_page_faults;
    uint64_t pages_swapped_in;
    uint64_t pages_swapped_out;
    
    uint64_t kernel_memory;
    uint64_t slab_memory;
    uint64_t vmalloc_memory;
    
    float usage_percent;
    uint32_t pressure_level;
} memory_stats_t;

typedef struct {
    uint32_t pid;
    uint32_t ppid;
    char name[64];
    char cmdline[256];
    
    process_state_t state;
    int32_t priority;
    int32_t nice;
    
    uint64_t memory_usage;
    uint64_t virtual_memory;
    uint64_t resident_memory;
    uint64_t shared_memory;
    
    float cpu_usage;
    uint64_t cpu_time;
    
    uint32_t open_files;
    uint32_t network_connections;
    uint32_t thread_count;
    
    uint64_t start_time;
} process_stats_t;

typedef struct {
    uint32_t interfaces_count;
    uint64_t bytes_received;
    uint64_t bytes_transmitted;
    uint64_t packets_received;
    uint64_t packets_transmitted;
    uint64_t errors_received;
    uint64_t errors_transmitted;
    uint64_t dropped_packets;
    
    uint32_t tcp_connections;
    uint32_t udp_connections;
    uint32_t active_sockets;
    
    float throughput_in;
    float throughput_out;
} network_stats_t;

typedef struct {
    char name[32];
    char type[16];
    bool up;
    uint32_t speed;
    uint64_t bytes_received;
    uint64_t bytes_transmitted;
    uint64_t packets_received;
    uint64_t packets_transmitted;
    uint64_t errors;
    uint64_t dropped;
} network_interface_t;

typedef struct {
    uint32_t devices_count;
    uint64_t reads_completed;
    uint64_t writes_completed;
    uint64_t bytes_read;
    uint64_t bytes_written;
    uint64_t io_time;
    uint32_t queue_depth;
    
    float read_throughput;
    float write_throughput;
    float utilization;
} storage_stats_t;

typedef struct {
    char device[32];
    char filesystem[16];
    char mount_point[128];
    uint64_t total_space;
    uint64_t used_space;
    uint64_t available_space;
    float usage_percent;
    uint32_t inodes_total;
    uint32_t inodes_used;
    float inode_usage_percent;
} filesystem_stats_t;

typedef struct {
    uint32_t id;
    char name[64];
    uint32_t temperature;
    uint32_t critical_temp;
    uint32_t max_temp;
    bool alarm;
} thermal_sensor_t;

typedef struct {
    uint32_t sensor_count;
    thermal_sensor_t sensors[MAX_THERMAL_SENSORS];
    uint32_t highest_temp;
    uint32_t average_temp;
    uint32_t fan_speeds[8];
} thermal_stats_t;

typedef struct {
    uint32_t failed_logins;
    uint32_t successful_logins;
    uint32_t privilege_escalations;
    uint32_t suspicious_activities;
    uint32_t firewall_blocks;
    uint32_t intrusion_attempts;
    
    bool integrity_check_passed;
    uint32_t modified_files;
    uint32_t suspicious_processes;
} security_stats_t;

typedef struct {
    uint64_t timestamp;
    float cpu_usage;
    float memory_usage;
    float disk_usage;
    float network_throughput;
    float load_average;
    uint64_t context_switches;
    uint64_t interrupts_per_second;
    uint64_t page_faults_per_second;
} performance_metrics_t;

typedef struct {
    uint64_t uptime;
    float cpu_usage;
    float memory_usage;
    float disk_usage;
    uint64_t network_activity;
    uint32_t process_count;
    uint32_t thread_count;
    float load_average;
    uint32_t temperature;
    uint32_t power_state;
    system_health_t health;
} system_status_t;

typedef void (*alert_callback_t)(alert_type_t type, float value, float threshold);

typedef struct {
    alert_type_t type;
    float threshold;
    alert_callback_t callback;
    bool enabled;
    bool triggered;
    uint64_t last_triggered;
    uint32_t trigger_count;
} performance_alert_t;

typedef struct {
    uint32_t pid;
    float cpu_usage;
    uint64_t memory_usage;
    char name[64];
} process_monitor_t;

typedef struct {
    network_interface_t interfaces[MAX_NETWORK_INTERFACES];
    uint32_t interface_count;
    uint64_t total_bandwidth_in;
    uint64_t total_bandwidth_out;
    uint32_t suspicious_connections;
} network_monitor_t;

typedef struct {
    filesystem_stats_t filesystems[MAX_STORAGE_DEVICES];
    uint32_t filesystem_count;
    uint32_t smart_warnings;
    uint32_t disk_errors;
} storage_monitor_t;

typedef struct {
    uint32_t active_threats;
    uint32_t blocked_connections;
    uint32_t quarantined_files;
    bool real_time_protection;
} security_monitor_t;

typedef struct {
    char system_name[64];
    char version_string[64];
    uint8_t version_major;
    uint8_t version_minor;
    uint64_t start_time;
    
    uint32_t cpu_cores;
    uint64_t total_memory;
    uint32_t page_size;
    
    float overall_cpu_usage;
    float load_average_1min;
    float load_average_5min;
    float load_average_15min;
    
    cpu_stats_t cpu_stats[MAX_CPU_CORES];
    memory_stats_t memory_stats;
    
    uint32_t process_count;
    uint32_t thread_count;
    process_stats_t process_stats[MAX_MONITORED_PROCESSES];
    
    network_stats_t network_stats;
    storage_stats_t storage_stats;
    thermal_stats_t thermal_stats;
    security_stats_t security_stats;
    
    performance_alert_t alerts[MAX_ALERTS];
    uint32_t alert_count;
} system_monitor_t;

void init_system_monitor(void);
void cleanup_system_monitor(void);

void setup_system_monitoring(void);
void initialize_performance_counters(void);
void setup_alerting_system(void);
void start_monitoring_threads(void);

void cpu_monitor_thread(void* arg);
void memory_monitor_thread(void* arg);
void process_monitor_thread(void* arg);
void network_monitor_thread(void* arg);
void storage_monitor_thread(void* arg);
void thermal_monitor_thread(void* arg);
void security_monitor_thread(void* arg);
void performance_analyzer_thread(void* arg);

void update_cpu_statistics(void);
void update_memory_statistics(void);
void update_network_statistics(void);
void update_storage_statistics(void);
void update_thermal_sensors(void);
void update_performance_history(void);

void scan_running_processes(void);
void monitor_cpu_frequency_scaling(void);
void check_cpu_thermal_state(void);
void detect_cpu_anomalies(void);

void monitor_memory_pressure(void);
void detect_memory_leaks(void);
void check_swap_usage(void);

void monitor_network_interfaces(void);
void analyze_network_traffic(void);
void detect_network_anomalies(void);

void monitor_disk_health(void);
void analyze_io_patterns(void);
void check_filesystem_usage(void);

void check_thermal_thresholds(void);
void analyze_cooling_performance(void);

void monitor_security_events(void);
void analyze_system_integrity(void);
void check_intrusion_detection(void);
void monitor_privilege_escalations(void);

void analyze_system_performance(void);
void detect_performance_bottlenecks(void);
void generate_performance_recommendations(void);

void detect_process_anomalies(void);
void check_resource_limits(void);

void update_interface_statistics(void);
void calculate_network_throughput(void);
void update_filesystem_usage(void);
void monitor_disk_temperatures(void);
void check_smart_status(void);

void check_file_integrity(void);
void monitor_network_connections(void);
void analyze_process_behavior(void);

system_status_t get_system_status(void);
void generate_system_report(const char* filename);
void show_real_time_monitor(void);

void set_performance_alert(alert_type_t type, float threshold, alert_callback_t callback);
void remove_performance_alert(alert_type_t type);
void enable_alert(alert_type_t type);
void disable_alert(alert_type_t type);

void show_top_processes_by_cpu(uint32_t count);
void show_top_processes_by_memory(uint32_t count);
void show_network_connections(void);
void show_filesystem_usage(void);
void show_thermal_status(void);

void detect_hardware_components(void);
void initialize_sensor_monitoring(void);
void setup_event_logging(void);
void create_monitoring_filesystem(void);

void enable_cpu_performance_counters(void);
void setup_memory_tracking(void);
void initialize_io_statistics(void);
void setup_network_statistics(void);
void enable_thermal_monitoring(void);
void cleanup_performance_counters(void);
void save_performance_history(void);

uint32_t get_cpu_count(void);
uint64_t get_total_memory(void);
uint32_t get_page_size(void);
uint64_t get_current_timestamp(void);

float get_cpu_usage_percentage(uint32_t core);
uint64_t get_cpu_user_time(uint32_t core);
uint64_t get_cpu_system_time(uint32_t core);
uint64_t get_cpu_idle_time(uint32_t core);
uint64_t get_cpu_iowait_time(uint32_t core);
uint64_t get_cpu_irq_time(uint32_t core);
uint64_t get_cpu_softirq_time(uint32_t core);
uint32_t get_current_cpu_frequency(uint32_t core);
uint32_t read_cpu_temperature(uint32_t core);
uint32_t get_current_cpu_voltage(uint32_t core);
uint64_t get_cpu_context_switches(uint32_t core);
uint64_t get_cpu_interrupts(uint32_t core);
uint64_t get_cpu_cache_misses(uint32_t core);
uint64_t get_cpu_instructions_retired(uint32_t core);

void calculate_cpu_load_average(cpu_stats_t* cpu);
float calculate_overall_cpu_usage(void);
float get_load_average(uint32_t minutes);

uint64_t get_used_memory(void);
uint64_t get_free_memory(void);
uint64_t get_available_memory(void);
uint64_t get_cached_memory(void);
uint64_t get_buffered_memory(void);
uint64_t get_swap_total(void);
uint64_t get_swap_used(void);
uint64_t get_swap_free(void);
uint64_t get_page_fault_count(void);
uint64_t get_major_page_fault_count(void);
uint64_t get_pages_swapped_in(void);
uint64_t get_pages_swapped_out(void);
uint64_t get_kernel_memory_usage(void);
uint64_t get_slab_memory(void);
uint64_t get_vmalloc_memory(void);
uint32_t calculate_memory_pressure_level(void);

uint64_t get_process_memory_usage(process_t* process);
uint64_t get_process_virtual_memory(process_t* process);
uint64_t get_process_resident_memory(process_t* process);
uint64_t get_process_shared_memory(process_t* process);
float get_process_cpu_usage(process_t* process);
uint64_t get_process_cpu_time(process_t* process);
uint32_t count_process_open_files(process_t* process);
uint32_t count_process_network_connections(process_t* process);
uint32_t get_process_thread_count(process_t* process);

uint32_t get_network_interface_count(void);
uint64_t get_total_bytes_received(void);
uint64_t get_total_bytes_transmitted(void);
uint64_t get_total_packets_received(void);
uint64_t get_total_packets_transmitted(void);
uint64_t get_total_receive_errors(void);
uint64_t get_total_transmit_errors(void);
uint64_t get_total_dropped_packets(void);
uint32_t get_tcp_connection_count(void);
uint32_t get_udp_connection_count(void);
uint32_t get_active_socket_count(void);

uint32_t get_storage_device_count(void);
uint64_t get_total_reads_completed(void);
uint64_t get_total_writes_completed(void);
uint64_t get_total_bytes_read(void);
uint64_t get_total_bytes_written(void);
uint64_t get_total_io_time(void);
uint32_t get_average_queue_depth(void);

uint32_t get_thermal_sensor_count(void);
void get_thermal_sensor_name(uint32_t sensor_id, char* name, size_t size);
uint32_t read_thermal_sensor(uint32_t sensor_id);
uint32_t get_sensor_critical_temp(uint32_t sensor_id);
uint32_t get_sensor_max_temp(uint32_t sensor_id);
uint32_t find_highest_temperature(void);
uint32_t calculate_average_temperature(void);
uint32_t* get_fan_speeds(void);

uint32_t get_failed_login_count(void);
uint32_t get_successful_login_count(void);
uint32_t get_privilege_escalation_count(void);
uint32_t get_suspicious_activity_count(void);
uint32_t get_firewall_block_count(void);
uint32_t get_intrusion_attempt_count(void);

float calculate_disk_usage_percent(void);
float calculate_network_throughput_mbps(void);
uint64_t get_total_context_switches(void);
uint64_t get_interrupts_per_second(void);
uint64_t get_page_faults_per_second(void);
uint32_t get_current_power_state(void);

const char* system_health_to_string(system_health_t health);
const char* alert_type_to_string(alert_type_t type);
const char* format_uptime(uint64_t uptime);
const char* format_timestamp(uint64_t timestamp);
const char* format_size(uint64_t bytes);

void clear_screen(void);
void move_cursor(uint32_t x, uint32_t y);
void draw_progress_bar(float percentage, uint32_t width);
char check_keyboard_input(void);

void system_monitor_timer(void);

#endif
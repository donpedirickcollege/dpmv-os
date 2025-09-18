#include "system_monitor.h"
#include "kernel.h"
#include "memory.h"
#include "scheduler.h"
#include "network.h"
#include "power_management.h"
#include "security.h"

static system_monitor_t system_monitor;
static process_monitor_t process_monitors[MAX_MONITORED_PROCESSES];
static network_monitor_t network_monitor;
static storage_monitor_t storage_monitor;
static security_monitor_t security_monitor;
static performance_metrics_t performance_history[PERFORMANCE_HISTORY_SIZE];
static uint32_t history_index = 0;
static bool monitoring_active = false;

void init_system_monitor(void) {
    memset(&system_monitor, 0, sizeof(system_monitor_t));
    memset(process_monitors, 0, sizeof(process_monitors));
    memset(&network_monitor, 0, sizeof(network_monitor_t));
    memset(&storage_monitor, 0, sizeof(storage_monitor_t));
    memset(&security_monitor, 0, sizeof(security_monitor_t));
    memset(performance_history, 0, sizeof(performance_history));
    
    system_monitor.start_time = get_current_timestamp();
    system_monitor.version_major = 1;
    system_monitor.version_minor = 0;
    
    strcpy(system_monitor.system_name, "Don Pedrick College OS");
    strcpy(system_monitor.version_string, "DPMV OS v0.1 test");
    
    setup_system_monitoring();
    initialize_performance_counters();
    setup_alerting_system();
    start_monitoring_threads();
    
    monitoring_active = true;
    
    printf("Don Pedrick College OS - System Monitor v%d.%d initialized\n", 
           system_monitor.version_major, system_monitor.version_minor);
    printf("Developed by Dineth Nethsara | Support: +94741566800\n");
    printf("Advanced monitoring and performance analysis active\n");
}

void setup_system_monitoring(void) {
    system_monitor.cpu_cores = get_cpu_count();
    system_monitor.total_memory = get_total_memory();
    system_monitor.page_size = get_page_size();
    
    detect_hardware_components();
    initialize_sensor_monitoring();
    setup_event_logging();
    create_monitoring_filesystem();
}

void initialize_performance_counters(void) {
    enable_cpu_performance_counters();
    setup_memory_tracking();
    initialize_io_statistics();
    setup_network_statistics();
    enable_thermal_monitoring();
    
    for (uint32_t i = 0; i < PERFORMANCE_HISTORY_SIZE; i++) {
        performance_history[i].timestamp = 0;
    }
}

void start_monitoring_threads(void) {
    create_kernel_thread(cpu_monitor_thread, NULL, "cpu_monitor");
    create_kernel_thread(memory_monitor_thread, NULL, "memory_monitor");
    create_kernel_thread(process_monitor_thread, NULL, "process_monitor");
    create_kernel_thread(network_monitor_thread, NULL, "network_monitor");
    create_kernel_thread(storage_monitor_thread, NULL, "storage_monitor");
    create_kernel_thread(thermal_monitor_thread, NULL, "thermal_monitor");
    create_kernel_thread(security_monitor_thread, NULL, "security_monitor");
    create_kernel_thread(performance_analyzer_thread, NULL, "performance_analyzer");
    
    register_timer_callback(system_monitor_timer, 1000);
}

void cpu_monitor_thread(void* arg) {
    while (monitoring_active) {
        update_cpu_statistics();
        monitor_cpu_frequency_scaling();
        check_cpu_thermal_state();
        detect_cpu_anomalies();
        
        sleep(1000);
    }
}

void update_cpu_statistics(void) {
    for (uint32_t i = 0; i < system_monitor.cpu_cores; i++) {
        cpu_stats_t* cpu = &system_monitor.cpu_stats[i];
        
        cpu->core_id = i;
        cpu->usage_percent = get_cpu_usage_percentage(i);
        cpu->user_time = get_cpu_user_time(i);
        cpu->system_time = get_cpu_system_time(i);
        cpu->idle_time = get_cpu_idle_time(i);
        cpu->iowait_time = get_cpu_iowait_time(i);
        cpu->irq_time = get_cpu_irq_time(i);
        cpu->softirq_time = get_cpu_softirq_time(i);
        
        cpu->frequency = get_current_cpu_frequency(i);
        cpu->temperature = read_cpu_temperature(i);
        cpu->voltage = get_current_cpu_voltage(i);
        
        cpu->context_switches = get_cpu_context_switches(i);
        cpu->interrupts = get_cpu_interrupts(i);
        cpu->cache_misses = get_cpu_cache_misses(i);
        cpu->instructions_retired = get_cpu_instructions_retired(i);
        
        calculate_cpu_load_average(cpu);
    }
    
    system_monitor.overall_cpu_usage = calculate_overall_cpu_usage();
    system_monitor.load_average_1min = get_load_average(1);
    system_monitor.load_average_5min = get_load_average(5);
    system_monitor.load_average_15min = get_load_average(15);
}

void memory_monitor_thread(void* arg) {
    while (monitoring_active) {
        update_memory_statistics();
        monitor_memory_pressure();
        detect_memory_leaks();
        check_swap_usage();
        
        sleep(2000);
    }
}

void update_memory_statistics(void) {
    memory_stats_t* mem = &system_monitor.memory_stats;
    
    mem->total_memory = get_total_memory();
    mem->used_memory = get_used_memory();
    mem->free_memory = get_free_memory();
    mem->available_memory = get_available_memory();
    mem->cached_memory = get_cached_memory();
    mem->buffered_memory = get_buffered_memory();
    
    mem->swap_total = get_swap_total();
    mem->swap_used = get_swap_used();
    mem->swap_free = get_swap_free();
    
    mem->page_faults = get_page_fault_count();
    mem->major_page_faults = get_major_page_fault_count();
    mem->pages_swapped_in = get_pages_swapped_in();
    mem->pages_swapped_out = get_pages_swapped_out();
    
    mem->kernel_memory = get_kernel_memory_usage();
    mem->slab_memory = get_slab_memory();
    mem->vmalloc_memory = get_vmalloc_memory();
    
    mem->usage_percent = (mem->used_memory * 100) / mem->total_memory;
    mem->pressure_level = calculate_memory_pressure_level();
}

void process_monitor_thread(void* arg) {
    while (monitoring_active) {
        scan_running_processes();
        update_process_statistics();
        detect_process_anomalies();
        check_resource_limits();
        
        sleep(3000);
    }
}

void scan_running_processes(void) {
    system_monitor.process_count = 0;
    system_monitor.thread_count = 0;
    
    process_t* process_list = get_process_list();
    process_t* current = process_list;
    
    while (current && system_monitor.process_count < MAX_MONITORED_PROCESSES) {
        process_stats_t* stats = &system_monitor.process_stats[system_monitor.process_count];
        
        stats->pid = current->pid;
        stats->ppid = current->ppid;
        strncpy(stats->name, current->name, sizeof(stats->name) - 1);
        strncpy(stats->cmdline, current->cmdline, sizeof(stats->cmdline) - 1);
        
        stats->state = current->state;
        stats->priority = current->priority;
        stats->nice = current->nice;
        
        stats->memory_usage = get_process_memory_usage(current);
        stats->virtual_memory = get_process_virtual_memory(current);
        stats->resident_memory = get_process_resident_memory(current);
        stats->shared_memory = get_process_shared_memory(current);
        
        stats->cpu_usage = get_process_cpu_usage(current);
        stats->cpu_time = get_process_cpu_time(current);
        
        stats->open_files = count_process_open_files(current);
        stats->network_connections = count_process_network_connections(current);
        
        stats->thread_count = get_process_thread_count(current);
        system_monitor.thread_count += stats->thread_count;
        
        stats->start_time = current->start_time;
        
        system_monitor.process_count++;
        current = current->next;
    }
}

void network_monitor_thread(void* arg) {
    while (monitoring_active) {
        update_network_statistics();
        monitor_network_interfaces();
        analyze_network_traffic();
        detect_network_anomalies();
        
        sleep(2000);
    }
}

void update_network_statistics(void) {
    network_stats_t* net = &system_monitor.network_stats;
    
    net->interfaces_count = get_network_interface_count();
    net->bytes_received = get_total_bytes_received();
    net->bytes_transmitted = get_total_bytes_transmitted();
    net->packets_received = get_total_packets_received();
    net->packets_transmitted = get_total_packets_transmitted();
    net->errors_received = get_total_receive_errors();
    net->errors_transmitted = get_total_transmit_errors();
    net->dropped_packets = get_total_dropped_packets();
    
    net->tcp_connections = get_tcp_connection_count();
    net->udp_connections = get_udp_connection_count();
    net->active_sockets = get_active_socket_count();
    
    update_interface_statistics();
    calculate_network_throughput();
}

void storage_monitor_thread(void* arg) {
    while (monitoring_active) {
        update_storage_statistics();
        monitor_disk_health();
        analyze_io_patterns();
        check_filesystem_usage();
        
        sleep(5000);
    }
}

void update_storage_statistics(void) {
    storage_stats_t* storage = &system_monitor.storage_stats;
    
    storage->devices_count = get_storage_device_count();
    storage->reads_completed = get_total_reads_completed();
    storage->writes_completed = get_total_writes_completed();
    storage->bytes_read = get_total_bytes_read();
    storage->bytes_written = get_total_bytes_written();
    storage->io_time = get_total_io_time();
    storage->queue_depth = get_average_queue_depth();
    
    update_filesystem_usage();
    monitor_disk_temperatures();
    check_smart_status();
}

void thermal_monitor_thread(void* arg) {
    while (monitoring_active) {
        update_thermal_sensors();
        check_thermal_thresholds();
        analyze_cooling_performance();
        
        sleep(2000);
    }
}

void update_thermal_sensors(void) {
    thermal_stats_t* thermal = &system_monitor.thermal_stats;
    
    thermal->sensor_count = get_thermal_sensor_count();
    
    for (uint32_t i = 0; i < thermal->sensor_count && i < MAX_THERMAL_SENSORS; i++) {
        thermal_sensor_t* sensor = &thermal->sensors[i];
        
        sensor->id = i;
        get_thermal_sensor_name(i, sensor->name, sizeof(sensor->name));
        sensor->temperature = read_thermal_sensor(i);
        sensor->critical_temp = get_sensor_critical_temp(i);
        sensor->max_temp = get_sensor_max_temp(i);
        sensor->alarm = sensor->temperature > sensor->critical_temp;
    }
    
    thermal->highest_temp = find_highest_temperature();
    thermal->average_temp = calculate_average_temperature();
    thermal->fan_speeds = get_fan_speeds();
}

void security_monitor_thread(void* arg) {
    while (monitoring_active) {
        monitor_security_events();
        analyze_system_integrity();
        check_intrusion_detection();
        monitor_privilege_escalations();
        
        sleep(1000);
    }
}

void monitor_security_events(void) {
    security_stats_t* security = &system_monitor.security_stats;
    
    security->failed_logins = get_failed_login_count();
    security->successful_logins = get_successful_login_count();
    security->privilege_escalations = get_privilege_escalation_count();
    security->suspicious_activities = get_suspicious_activity_count();
    security->firewall_blocks = get_firewall_block_count();
    security->intrusion_attempts = get_intrusion_attempt_count();
    
    check_file_integrity();
    monitor_network_connections();
    analyze_process_behavior();
}

void performance_analyzer_thread(void* arg) {
    while (monitoring_active) {
        analyze_system_performance();
        detect_performance_bottlenecks();
        generate_performance_recommendations();
        update_performance_history();
        
        sleep(10000);
    }
}

void update_performance_history(void) {
    performance_metrics_t* current = &performance_history[history_index];
    
    current->timestamp = get_current_timestamp();
    current->cpu_usage = system_monitor.overall_cpu_usage;
    current->memory_usage = system_monitor.memory_stats.usage_percent;
    current->disk_usage = calculate_disk_usage_percent();
    current->network_throughput = calculate_network_throughput_mbps();
    current->load_average = system_monitor.load_average_1min;
    current->context_switches = get_total_context_switches();
    current->interrupts_per_second = get_interrupts_per_second();
    current->page_faults_per_second = get_page_faults_per_second();
    
    history_index = (history_index + 1) % PERFORMANCE_HISTORY_SIZE;
}

system_status_t get_system_status(void) {
    system_status_t status;
    
    status.uptime = get_current_timestamp() - system_monitor.start_time;
    status.cpu_usage = system_monitor.overall_cpu_usage;
    status.memory_usage = system_monitor.memory_stats.usage_percent;
    status.disk_usage = calculate_disk_usage_percent();
    status.network_activity = system_monitor.network_stats.bytes_transmitted + 
                             system_monitor.network_stats.bytes_received;
    
    status.process_count = system_monitor.process_count;
    status.thread_count = system_monitor.thread_count;
    status.load_average = system_monitor.load_average_1min;
    
    status.temperature = system_monitor.thermal_stats.highest_temp;
    status.power_state = get_current_power_state();
    
    if (status.cpu_usage > 90 || status.memory_usage > 95 || 
        status.temperature > 85 || status.load_average > system_monitor.cpu_cores * 2) {
        status.health = SYSTEM_HEALTH_CRITICAL;
    } else if (status.cpu_usage > 70 || status.memory_usage > 80 || 
               status.temperature > 75) {
        status.health = SYSTEM_HEALTH_WARNING;
    } else {
        status.health = SYSTEM_HEALTH_GOOD;
    }
    
    return status;
}

void generate_system_report(const char* filename) {
    FILE* report = fopen(filename, "w");
    if (!report) {
        printf("Failed to create system report: %s\n", filename);
        return;
    }
    
    fprintf(report, "Don Pedrick College OS - System Report\n");
    fprintf(report, "Generated: %s\n", format_timestamp(get_current_timestamp()));
    fprintf(report, "Developed by Dineth Nethsara | Support: +94741566800\n");
    fprintf(report, "================================================\n\n");
    
    system_status_t status = get_system_status();
    
    fprintf(report, "System Overview:\n");
    fprintf(report, "  System: %s\n", system_monitor.system_name);
    fprintf(report, "  Version: %s\n", system_monitor.version_string);
    fprintf(report, "  Uptime: %s\n", format_uptime(status.uptime));
    fprintf(report, "  Health: %s\n", system_health_to_string(status.health));
    fprintf(report, "\n");
    
    fprintf(report, "CPU Statistics:\n");
    fprintf(report, "  Cores: %d\n", system_monitor.cpu_cores);
    fprintf(report, "  Overall Usage: %.1f%%\n", system_monitor.overall_cpu_usage);
    fprintf(report, "  Load Average: %.2f (1m), %.2f (5m), %.2f (15m)\n",
            system_monitor.load_average_1min, system_monitor.load_average_5min,
            system_monitor.load_average_15min);
    fprintf(report, "\n");
    
    fprintf(report, "Memory Statistics:\n");
    fprintf(report, "  Total: %s\n", format_size(system_monitor.memory_stats.total_memory));
    fprintf(report, "  Used: %s (%.1f%%)\n", 
            format_size(system_monitor.memory_stats.used_memory),
            system_monitor.memory_stats.usage_percent);
    fprintf(report, "  Available: %s\n", format_size(system_monitor.memory_stats.available_memory));
    fprintf(report, "  Cached: %s\n", format_size(system_monitor.memory_stats.cached_memory));
    fprintf(report, "\n");
    
    fprintf(report, "Process Statistics:\n");
    fprintf(report, "  Running Processes: %d\n", system_monitor.process_count);
    fprintf(report, "  Total Threads: %d\n", system_monitor.thread_count);
    fprintf(report, "\n");
    
    fprintf(report, "Network Statistics:\n");
    fprintf(report, "  Interfaces: %d\n", system_monitor.network_stats.interfaces_count);
    fprintf(report, "  Bytes Received: %s\n", format_size(system_monitor.network_stats.bytes_received));
    fprintf(report, "  Bytes Transmitted: %s\n", format_size(system_monitor.network_stats.bytes_transmitted));
    fprintf(report, "  TCP Connections: %d\n", system_monitor.network_stats.tcp_connections);
    fprintf(report, "\n");
    
    fprintf(report, "Storage Statistics:\n");
    fprintf(report, "  Storage Devices: %d\n", system_monitor.storage_stats.devices_count);
    fprintf(report, "  Bytes Read: %s\n", format_size(system_monitor.storage_stats.bytes_read));
    fprintf(report, "  Bytes Written: %s\n", format_size(system_monitor.storage_stats.bytes_written));
    fprintf(report, "\n");
    
    fprintf(report, "Thermal Statistics:\n");
    fprintf(report, "  Sensors: %d\n", system_monitor.thermal_stats.sensor_count);
    fprintf(report, "  Highest Temperature: %d°C\n", system_monitor.thermal_stats.highest_temp);
    fprintf(report, "  Average Temperature: %d°C\n", system_monitor.thermal_stats.average_temp);
    fprintf(report, "\n");
    
    fprintf(report, "Security Statistics:\n");
    fprintf(report, "  Failed Logins: %d\n", system_monitor.security_stats.failed_logins);
    fprintf(report, "  Firewall Blocks: %d\n", system_monitor.security_stats.firewall_blocks);
    fprintf(report, "  Intrusion Attempts: %d\n", system_monitor.security_stats.intrusion_attempts);
    fprintf(report, "\n");
    
    fclose(report);
    
    printf("System report generated: %s\n", filename);
}

void show_real_time_monitor(void) {
    clear_screen();
    
    while (true) {
        move_cursor(0, 0);
        
        printf("Don Pedrick College OS - Real-Time System Monitor\n");
        printf("Developed by Dineth Nethsara | Support: +94741566800\n");
        printf("================================================================\n");
        
        system_status_t status = get_system_status();
        
        printf("System Health: %s | Uptime: %s\n", 
               system_health_to_string(status.health), format_uptime(status.uptime));
        printf("\n");
        
        printf("CPU Usage: [");
        draw_progress_bar(system_monitor.overall_cpu_usage, 40);
        printf("] %.1f%%\n", system_monitor.overall_cpu_usage);
        
        printf("Memory:    [");
        draw_progress_bar(system_monitor.memory_stats.usage_percent, 40);
        printf("] %.1f%% (%s/%s)\n", 
               system_monitor.memory_stats.usage_percent,
               format_size(system_monitor.memory_stats.used_memory),
               format_size(system_monitor.memory_stats.total_memory));
        
        printf("Load Avg:  %.2f, %.2f, %.2f\n",
               system_monitor.load_average_1min, 
               system_monitor.load_average_5min,
               system_monitor.load_average_15min);
        
        printf("Processes: %d | Threads: %d | Temperature: %d°C\n",
               system_monitor.process_count, system_monitor.thread_count,
               system_monitor.thermal_stats.highest_temp);
        
        printf("\nTop Processes by CPU:\n");
        show_top_processes_by_cpu(5);
        
        printf("\nTop Processes by Memory:\n");
        show_top_processes_by_memory(5);
        
        printf("\nPress 'q' to quit\n");
        
        if (check_keyboard_input() == 'q') {
            break;
        }
        
        sleep(1000);
    }
    
    clear_screen();
}

void set_performance_alert(alert_type_t type, float threshold, alert_callback_t callback) {
    if (system_monitor.alert_count >= MAX_ALERTS) {
        printf("Maximum alerts reached\n");
        return;
    }
    
    performance_alert_t* alert = &system_monitor.alerts[system_monitor.alert_count];
    
    alert->type = type;
    alert->threshold = threshold;
    alert->callback = callback;
    alert->enabled = true;
    alert->triggered = false;
    
    system_monitor.alert_count++;
    
    printf("Performance alert set: %s threshold %.1f\n", 
           alert_type_to_string(type), threshold);
}

void cleanup_system_monitor(void) {
    monitoring_active = false;
    
    cleanup_performance_counters();
    save_performance_history();
    
    printf("System monitor cleaned up\n");
}
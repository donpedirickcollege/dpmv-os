#include "power_management.h"
#include "kernel.h"
#include "memory.h"
#include "drivers.h"
#include "interrupts.h"
#include "scheduler.h"

static power_manager_t power_manager;
static cpu_power_state_t cpu_states[MAX_CPU_CORES];
static device_power_state_t device_states[MAX_POWER_DEVICES];
static power_policy_t current_policy = POWER_POLICY_BALANCED;
static bool acpi_enabled = false;
static uint32_t registered_devices = 0;

void init_power_management(void) {
    memset(&power_manager, 0, sizeof(power_manager_t));
    memset(cpu_states, 0, sizeof(cpu_states));
    memset(device_states, 0, sizeof(device_states));
    
    detect_power_capabilities();
    initialize_acpi();
    setup_power_states();
    register_power_callbacks();
    start_power_monitor();
    
    printf("Don Pedrick College OS - Advanced Power Management v1.0 initialized\n");
    printf("Developed by Dineth Nethsara | Support: +94741566800\n");
}

void detect_power_capabilities(void) {
    power_manager.battery_present = detect_battery();
    power_manager.ac_adapter_present = detect_ac_adapter();
    power_manager.thermal_zones = detect_thermal_zones();
    power_manager.cpu_frequency_scaling = detect_cpu_scaling();
    power_manager.gpu_power_management = detect_gpu_power_mgmt();
    
    if (power_manager.battery_present) {
        init_battery_monitoring();
    }
    
    if (power_manager.cpu_frequency_scaling) {
        init_cpu_frequency_scaling();
    }
}

void initialize_acpi(void) {
    acpi_rsdp_t* rsdp = find_acpi_rsdp();
    if (!rsdp) {
        printf("ACPI not found, using legacy power management\n");
        return;
    }
    
    acpi_rsdt_t* rsdt = (acpi_rsdt_t*)rsdp->rsdt_address;
    
    parse_acpi_tables(rsdt);
    setup_acpi_gpe_handlers();
    enable_acpi_events();
    
    acpi_enabled = true;
    printf("ACPI power management enabled\n");
}

void setup_power_states(void) {
    setup_cpu_power_states();
    setup_device_power_states();
    setup_system_power_states();
    
    set_power_policy(POWER_POLICY_BALANCED);
}

void setup_cpu_power_states(void) {
    uint32_t cpu_count = get_cpu_count();
    
    for (uint32_t i = 0; i < cpu_count && i < MAX_CPU_CORES; i++) {
        cpu_power_state_t* cpu = &cpu_states[i];
        
        cpu->core_id = i;
        cpu->current_state = CPU_STATE_C0;
        cpu->frequency = get_cpu_base_frequency(i);
        cpu->voltage = get_cpu_voltage(i);
        cpu->temperature = 0;
        cpu->load_percentage = 0;
        cpu->power_consumption = 0;
        
        setup_cpu_c_states(cpu);
        setup_cpu_p_states(cpu);
        setup_cpu_thermal_throttling(cpu);
    }
}

void setup_cpu_c_states(cpu_power_state_t* cpu) {
    cpu->c_states[0] = (c_state_info_t){
        .state = CPU_STATE_C0,
        .latency = 0,
        .power = 100,
        .description = "Active"
    };
    
    cpu->c_states[1] = (c_state_info_t){
        .state = CPU_STATE_C1,
        .latency = 1,
        .power = 50,
        .description = "Halt"
    };
    
    cpu->c_states[2] = (c_state_info_t){
        .state = CPU_STATE_C2,
        .latency = 10,
        .power = 25,
        .description = "Stop Clock"
    };
    
    cpu->c_states[3] = (c_state_info_t){
        .state = CPU_STATE_C3,
        .latency = 50,
        .power = 10,
        .description = "Deep Sleep"
    };
    
    cpu->available_c_states = 4;
}

void setup_cpu_p_states(cpu_power_state_t* cpu) {
    cpu->max_frequency = get_cpu_max_frequency(cpu->core_id);
    cpu->min_frequency = get_cpu_min_frequency(cpu->core_id);
    cpu->turbo_frequency = get_cpu_turbo_frequency(cpu->core_id);
    
    uint32_t steps = 8;
    uint32_t freq_step = (cpu->max_frequency - cpu->min_frequency) / steps;
    
    for (uint32_t i = 0; i < steps && i < MAX_P_STATES; i++) {
        cpu->p_states[i].frequency = cpu->max_frequency - (i * freq_step);
        cpu->p_states[i].voltage = calculate_voltage_for_frequency(cpu->p_states[i].frequency);
        cpu->p_states[i].power = calculate_power_consumption(cpu->p_states[i].frequency, cpu->p_states[i].voltage);
    }
    
    cpu->available_p_states = steps;
}

void set_power_policy(power_policy_t policy) {
    current_policy = policy;
    
    switch (policy) {
        case POWER_POLICY_PERFORMANCE:
            apply_performance_policy();
            break;
        case POWER_POLICY_BALANCED:
            apply_balanced_policy();
            break;
        case POWER_POLICY_POWER_SAVER:
            apply_power_saver_policy();
            break;
        case POWER_POLICY_CUSTOM:
            apply_custom_policy();
            break;
    }
    
    notify_policy_change(policy);
}

void apply_performance_policy(void) {
    for (uint32_t i = 0; i < get_cpu_count() && i < MAX_CPU_CORES; i++) {
        cpu_power_state_t* cpu = &cpu_states[i];
        
        set_cpu_frequency(i, cpu->max_frequency);
        set_cpu_governor(i, CPU_GOVERNOR_PERFORMANCE);
        disable_cpu_throttling(i);
    }
    
    for (uint32_t i = 0; i < registered_devices; i++) {
        set_device_power_state(&device_states[i], DEVICE_STATE_D0);
    }
    
    power_manager.screen_timeout = 900;
    power_manager.sleep_timeout = 1800;
    power_manager.hibernate_timeout = 0;
}

void apply_balanced_policy(void) {
    for (uint32_t i = 0; i < get_cpu_count() && i < MAX_CPU_CORES; i++) {
        cpu_power_state_t* cpu = &cpu_states[i];
        
        set_cpu_governor(i, CPU_GOVERNOR_ONDEMAND);
        enable_cpu_throttling(i);
        set_cpu_frequency_range(i, cpu->min_frequency, cpu->max_frequency);
    }
    
    power_manager.screen_timeout = 600;
    power_manager.sleep_timeout = 1200;
    power_manager.hibernate_timeout = 3600;
}

void apply_power_saver_policy(void) {
    for (uint32_t i = 0; i < get_cpu_count() && i < MAX_CPU_CORES; i++) {
        cpu_power_state_t* cpu = &cpu_states[i];
        
        set_cpu_frequency(i, cpu->min_frequency);
        set_cpu_governor(i, CPU_GOVERNOR_POWERSAVE);
        enable_aggressive_throttling(i);
    }
    
    for (uint32_t i = 0; i < registered_devices; i++) {
        if (device_states[i].can_power_down) {
            set_device_power_state(&device_states[i], DEVICE_STATE_D1);
        }
    }
    
    power_manager.screen_timeout = 300;
    power_manager.sleep_timeout = 600;
    power_manager.hibernate_timeout = 1800;
    reduce_screen_brightness(50);
}

void register_power_device(device_t* device, power_device_callbacks_t* callbacks) {
    if (registered_devices >= MAX_POWER_DEVICES) return;
    
    device_power_state_t* dev_state = &device_states[registered_devices];
    
    dev_state->device = device;
    dev_state->callbacks = callbacks;
    dev_state->current_state = DEVICE_STATE_D0;
    dev_state->can_wake = callbacks->can_wake_system;
    dev_state->can_power_down = callbacks->supports_power_down;
    dev_state->power_consumption = measure_device_power(device);
    
    strncpy(dev_state->name, device->name, sizeof(dev_state->name) - 1);
    
    registered_devices++;
    
    printf("Power device registered: %s\n", dev_state->name);
}

void start_power_monitor(void) {
    create_kernel_thread(power_monitor_thread, NULL, "power_monitor");
    create_kernel_thread(thermal_monitor_thread, NULL, "thermal_monitor");
    create_kernel_thread(battery_monitor_thread, NULL, "battery_monitor");
    
    register_timer_callback(power_management_timer, 1000);
    
    power_manager.monitoring_active = true;
}

void power_monitor_thread(void* arg) {
    while (power_manager.monitoring_active) {
        update_cpu_power_states();
        update_device_power_states();
        optimize_power_usage();
        
        apply_dynamic_power_scaling();
        
        sleep(1000);
    }
}

void thermal_monitor_thread(void* arg) {
    while (power_manager.monitoring_active) {
        for (uint32_t i = 0; i < get_cpu_count() && i < MAX_CPU_CORES; i++) {
            uint32_t temp = read_cpu_temperature(i);
            cpu_states[i].temperature = temp;
            
            if (temp > CPU_THERMAL_CRITICAL) {
                emergency_thermal_shutdown();
                break;
            } else if (temp > CPU_THERMAL_HOT) {
                apply_thermal_throttling(i, 75);
            } else if (temp > CPU_THERMAL_WARM) {
                apply_thermal_throttling(i, 90);
            } else {
                remove_thermal_throttling(i);
            }
        }
        
        check_gpu_temperature();
        check_system_temperature();
        
        sleep(2000);
    }
}

void battery_monitor_thread(void* arg) {
    if (!power_manager.battery_present) return;
    
    while (power_manager.monitoring_active) {
        battery_info_t battery = get_battery_status();
        
        power_manager.battery_level = battery.charge_percentage;
        power_manager.battery_time_remaining = battery.time_remaining;
        power_manager.is_charging = battery.is_charging;
        
        if (battery.charge_percentage <= 5 && !battery.is_charging) {
            trigger_critical_battery_action();
        } else if (battery.charge_percentage <= 10 && !battery.is_charging) {
            trigger_low_battery_warning();
        }
        
        if (battery.is_charging && battery.charge_percentage >= 95) {
            optimize_charging_rate();
        }
        
        update_power_profile_based_on_battery();
        
        sleep(5000);
    }
}

void update_cpu_power_states(void) {
    for (uint32_t i = 0; i < get_cpu_count() && i < MAX_CPU_CORES; i++) {
        cpu_power_state_t* cpu = &cpu_states[i];
        
        cpu->load_percentage = get_cpu_load(i);
        cpu->frequency = get_current_cpu_frequency(i);
        cpu->voltage = get_current_cpu_voltage(i);
        cpu->power_consumption = calculate_cpu_power_consumption(cpu);
        
        decide_cpu_state_transition(cpu);
    }
}

void decide_cpu_state_transition(cpu_power_state_t* cpu) {
    if (cpu->load_percentage > 80) {
        request_cpu_frequency_increase(cpu->core_id);
    } else if (cpu->load_percentage < 20) {
        if (can_enter_deeper_c_state(cpu)) {
            request_cpu_c_state_transition(cpu->core_id, get_optimal_c_state(cpu));
        } else {
            request_cpu_frequency_decrease(cpu->core_id);
        }
    }
}

void apply_dynamic_power_scaling(void) {
    uint32_t system_load = calculate_system_load();
    uint32_t thermal_pressure = calculate_thermal_pressure();
    uint32_t power_budget = calculate_available_power_budget();
    
    if (system_load > 90 && thermal_pressure < 70 && power_budget > 80) {
        enable_turbo_boost();
    } else if (thermal_pressure > 85 || power_budget < 30) {
        disable_turbo_boost();
        apply_aggressive_throttling();
    }
    
    balance_cpu_gpu_power_allocation();
    optimize_memory_power_states();
}

void suspend_to_ram(void) {
    printf("Entering S3 Sleep State (Suspend to RAM)...\n");
    
    save_system_state();
    
    for (uint32_t i = 0; i < registered_devices; i++) {
        suspend_device(&device_states[i]);
    }
    
    save_cpu_context();
    disable_non_essential_devices();
    
    enter_acpi_s3_state();
}

void suspend_to_disk(void) {
    printf("Entering S4 Hibernate State (Suspend to Disk)...\n");
    
    create_hibernate_image();
    
    for (uint32_t i = 0; i < registered_devices; i++) {
        hibernate_device(&device_states[i]);
    }
    
    write_hibernate_signature();
    enter_acpi_s4_state();
}

void resume_from_suspend(void) {
    printf("Resuming from S3 Sleep State...\n");
    
    restore_cpu_context();
    
    for (uint32_t i = 0; i < registered_devices; i++) {
        resume_device(&device_states[i]);
    }
    
    restore_system_state();
    
    printf("System resumed successfully\n");
}

void emergency_thermal_shutdown(void) {
    printf("CRITICAL THERMAL EMERGENCY - SHUTTING DOWN SYSTEM\n");
    
    disable_all_non_essential_devices();
    
    for (uint32_t i = 0; i < get_cpu_count(); i++) {
        set_cpu_frequency(i, cpu_states[i].min_frequency);
    }
    
    save_critical_data();
    
    schedule_emergency_shutdown(5000);
}

power_statistics_t get_power_statistics(void) {
    power_statistics_t stats;
    
    stats.total_power_consumption = calculate_total_power_consumption();
    stats.cpu_power_consumption = calculate_cpu_total_power();
    stats.gpu_power_consumption = calculate_gpu_power();
    stats.memory_power_consumption = calculate_memory_power();
    stats.storage_power_consumption = calculate_storage_power();
    stats.network_power_consumption = calculate_network_power();
    
    stats.battery_level = power_manager.battery_level;
    stats.estimated_battery_life = power_manager.battery_time_remaining;
    stats.thermal_state = calculate_thermal_state();
    stats.current_policy = current_policy;
    
    return stats;
}

void cleanup_power_management(void) {
    power_manager.monitoring_active = false;
    
    for (uint32_t i = 0; i < registered_devices; i++) {
        if (device_states[i].callbacks && device_states[i].callbacks->cleanup) {
            device_states[i].callbacks->cleanup(device_states[i].device);
        }
    }
    
    cleanup_acpi();
    
    printf("Power management system cleaned up\n");
}
#include "virtualization.h"
#include "kernel.h"
#include "memory.h"
#include "scheduler.h"
#include "security.h"
#include "network.h"

static virtualization_manager_t virt_manager;
static virtual_machine_t virtual_machines[MAX_VIRTUAL_MACHINES];
static container_t containers[MAX_CONTAINERS];
static hypervisor_t hypervisor;
static uint32_t vm_count = 0;
static uint32_t container_count = 0;

void init_virtualization_system(void) {
    memset(&virt_manager, 0, sizeof(virtualization_manager_t));
    memset(virtual_machines, 0, sizeof(virtual_machines));
    memset(containers, 0, sizeof(containers));
    memset(&hypervisor, 0, sizeof(hypervisor_t));
    
    virt_manager.version_major = 1;
    virt_manager.version_minor = 0;
    virt_manager.initialized = true;
    
    strcpy(virt_manager.system_name, "Don Pedrick Virtualization Engine");
    
    detect_virtualization_capabilities();
    initialize_hypervisor();
    setup_container_runtime();
    create_virtual_network_infrastructure();
    setup_storage_virtualization();
    
    printf("Don Pedrick College OS - Virtualization System v%d.%d initialized\n", 
           virt_manager.version_major, virt_manager.version_minor);
    printf("Developed by Dineth Nethsara | Support: +94741566800\n");
    printf("Advanced VM and container support enabled\n");
}

void detect_virtualization_capabilities(void) {
    virt_manager.hardware_vt_support = check_hardware_virtualization();
    virt_manager.nested_virtualization = check_nested_virtualization();
    virt_manager.iommu_support = check_iommu_support();
    virt_manager.sr_iov_support = check_sr_iov_support();
    
    virt_manager.max_vcpus = get_max_vcpus();
    virt_manager.max_memory = get_max_guest_memory();
    
    if (virt_manager.hardware_vt_support) {
        printf("Hardware virtualization support detected\n");
        enable_hardware_virtualization();
    }
    
    if (virt_manager.iommu_support) {
        printf("IOMMU support detected, enabling device passthrough\n");
        initialize_iommu();
    }
}

void initialize_hypervisor(void) {
    if (!virt_manager.hardware_vt_support) {
        printf("Hardware virtualization not available, using software emulation\n");
        hypervisor.type = HYPERVISOR_SOFTWARE;
    } else {
        hypervisor.type = HYPERVISOR_HARDWARE;
    }
    
    strcpy(hypervisor.name, "Don Pedrick Hypervisor");
    hypervisor.version_major = 1;
    hypervisor.version_minor = 0;
    
    setup_vmcs_regions();
    initialize_ept_tables();
    setup_interrupt_virtualization();
    create_hypervisor_threads();
    
    hypervisor.active = true;
    
    printf("Hypervisor initialized: %s v%d.%d\n", 
           hypervisor.name, hypervisor.version_major, hypervisor.version_minor);
}

void setup_container_runtime(void) {
    initialize_cgroups();
    setup_namespaces();
    initialize_overlay_filesystem();
    create_container_network();
    setup_seccomp_filters();
    
    printf("Container runtime initialized\n");
}

uint32_t create_virtual_machine(vm_config_t* config) {
    if (vm_count >= MAX_VIRTUAL_MACHINES) {
        printf("Maximum number of VMs reached\n");
        return VM_INVALID_ID;
    }
    
    virtual_machine_t* vm = &virtual_machines[vm_count];
    
    vm->id = vm_count;
    vm->state = VM_STATE_CREATED;
    strncpy(vm->name, config->name, sizeof(vm->name) - 1);
    
    vm->vcpus = config->vcpus;
    vm->memory_size = config->memory_size;
    vm->disk_size = config->disk_size;
    
    if (allocate_vm_memory(vm) != 0) {
        printf("Failed to allocate memory for VM: %s\n", config->name);
        return VM_INVALID_ID;
    }
    
    if (create_vm_disk(vm, config) != 0) {
        printf("Failed to create disk for VM: %s\n", config->name);
        free_vm_memory(vm);
        return VM_INVALID_ID;
    }
    
    setup_vm_vcpus(vm);
    create_vm_network_interface(vm, config);
    initialize_vm_devices(vm, config);
    
    vm->creation_time = get_current_timestamp();
    vm_count++;
    
    printf("Virtual machine created: %s (ID: %d)\n", vm->name, vm->id);
    return vm->id;
}

int start_virtual_machine(uint32_t vm_id) {
    if (vm_id >= vm_count) {
        return -1;
    }
    
    virtual_machine_t* vm = &virtual_machines[vm_id];
    
    if (vm->state != VM_STATE_CREATED && vm->state != VM_STATE_STOPPED) {
        printf("VM %s is not in a startable state\n", vm->name);
        return -1;
    }
    
    printf("Starting virtual machine: %s\n", vm->name);
    
    if (load_vm_firmware(vm) != 0) {
        printf("Failed to load firmware for VM: %s\n", vm->name);
        return -1;
    }
    
    if (setup_vm_execution_context(vm) != 0) {
        printf("Failed to setup execution context for VM: %s\n", vm->name);
        return -1;
    }
    
    create_vm_thread(vm);
    
    vm->state = VM_STATE_RUNNING;
    vm->start_time = get_current_timestamp();
    
    printf("Virtual machine started: %s\n", vm->name);
    return 0;
}

int stop_virtual_machine(uint32_t vm_id) {
    if (vm_id >= vm_count) {
        return -1;
    }
    
    virtual_machine_t* vm = &virtual_machines[vm_id];
    
    if (vm->state != VM_STATE_RUNNING) {
        printf("VM %s is not running\n", vm->name);
        return -1;
    }
    
    printf("Stopping virtual machine: %s\n", vm->name);
    
    send_shutdown_signal_to_vm(vm);
    
    uint32_t timeout = 30000;
    while (vm->state == VM_STATE_RUNNING && timeout > 0) {
        sleep(100);
        timeout -= 100;
    }
    
    if (vm->state == VM_STATE_RUNNING) {
        printf("VM did not shutdown gracefully, forcing stop\n");
        force_stop_vm(vm);
    }
    
    cleanup_vm_execution_context(vm);
    vm->state = VM_STATE_STOPPED;
    
    printf("Virtual machine stopped: %s\n", vm->name);
    return 0;
}

int pause_virtual_machine(uint32_t vm_id) {
    if (vm_id >= vm_count) {
        return -1;
    }
    
    virtual_machine_t* vm = &virtual_machines[vm_id];
    
    if (vm->state != VM_STATE_RUNNING) {
        printf("VM %s is not running\n", vm->name);
        return -1;
    }
    
    suspend_vm_vcpus(vm);
    vm->state = VM_STATE_PAUSED;
    
    printf("Virtual machine paused: %s\n", vm->name);
    return 0;
}

int resume_virtual_machine(uint32_t vm_id) {
    if (vm_id >= vm_count) {
        return -1;
    }
    
    virtual_machine_t* vm = &virtual_machines[vm_id];
    
    if (vm->state != VM_STATE_PAUSED) {
        printf("VM %s is not paused\n", vm->name);
        return -1;
    }
    
    resume_vm_vcpus(vm);
    vm->state = VM_STATE_RUNNING;
    
    printf("Virtual machine resumed: %s\n", vm->name);
    return 0;
}

uint32_t create_container(container_config_t* config) {
    if (container_count >= MAX_CONTAINERS) {
        printf("Maximum number of containers reached\n");
        return CONTAINER_INVALID_ID;
    }
    
    container_t* container = &containers[container_count];
    
    container->id = container_count;
    container->state = CONTAINER_STATE_CREATED;
    strncpy(container->name, config->name, sizeof(container->name) - 1);
    strncpy(container->image, config->image, sizeof(container->image) - 1);
    
    container->memory_limit = config->memory_limit;
    container->cpu_limit = config->cpu_limit;
    
    if (create_container_namespaces(container) != 0) {
        printf("Failed to create namespaces for container: %s\n", config->name);
        return CONTAINER_INVALID_ID;
    }
    
    if (setup_container_cgroups(container) != 0) {
        printf("Failed to setup cgroups for container: %s\n", config->name);
        cleanup_container_namespaces(container);
        return CONTAINER_INVALID_ID;
    }
    
    if (setup_container_filesystem(container, config) != 0) {
        printf("Failed to setup filesystem for container: %s\n", config->name);
        cleanup_container_cgroups(container);
        cleanup_container_namespaces(container);
        return CONTAINER_INVALID_ID;
    }
    
    setup_container_network(container, config);
    apply_container_security_policies(container, config);
    
    container->creation_time = get_current_timestamp();
    container_count++;
    
    printf("Container created: %s (ID: %d)\n", container->name, container->id);
    return container->id;
}

int start_container(uint32_t container_id) {
    if (container_id >= container_count) {
        return -1;
    }
    
    container_t* container = &containers[container_id];
    
    if (container->state != CONTAINER_STATE_CREATED && 
        container->state != CONTAINER_STATE_STOPPED) {
        printf("Container %s is not in a startable state\n", container->name);
        return -1;
    }
    
    printf("Starting container: %s\n", container->name);
    
    if (prepare_container_environment(container) != 0) {
        printf("Failed to prepare environment for container: %s\n", container->name);
        return -1;
    }
    
    if (spawn_container_process(container) != 0) {
        printf("Failed to spawn process for container: %s\n", container->name);
        return -1;
    }
    
    container->state = CONTAINER_STATE_RUNNING;
    container->start_time = get_current_timestamp();
    
    printf("Container started: %s\n", container->name);
    return 0;
}

int stop_container(uint32_t container_id) {
    if (container_id >= container_count) {
        return -1;
    }
    
    container_t* container = &containers[container_id];
    
    if (container->state != CONTAINER_STATE_RUNNING) {
        printf("Container %s is not running\n", container->name);
        return -1;
    }
    
    printf("Stopping container: %s\n", container->name);
    
    send_signal_to_container_process(container, SIGTERM);
    
    uint32_t timeout = 10000;
    while (container->state == CONTAINER_STATE_RUNNING && timeout > 0) {
        sleep(100);
        timeout -= 100;
    }
    
    if (container->state == CONTAINER_STATE_RUNNING) {
        printf("Container did not stop gracefully, sending SIGKILL\n");
        send_signal_to_container_process(container, SIGKILL);
    }
    
    cleanup_container_environment(container);
    container->state = CONTAINER_STATE_STOPPED;
    
    printf("Container stopped: %s\n", container->name);
    return 0;
}

int allocate_vm_memory(virtual_machine_t* vm) {
    vm->guest_physical_memory = allocate_contiguous_memory(vm->memory_size);
    if (!vm->guest_physical_memory) {
        return -1;
    }
    
    vm->ept_root = create_ept_page_table(vm);
    if (!vm->ept_root) {
        free_contiguous_memory(vm->guest_physical_memory, vm->memory_size);
        return -1;
    }
    
    map_guest_memory_to_ept(vm);
    
    return 0;
}

void setup_vm_vcpus(virtual_machine_t* vm) {
    for (uint32_t i = 0; i < vm->vcpus; i++) {
        vcpu_t* vcpu = &vm->vcpu_list[i];
        
        vcpu->id = i;
        vcpu->vm = vm;
        vcpu->state = VCPU_STATE_CREATED;
        
        allocate_vmcs_region(vcpu);
        initialize_vcpu_registers(vcpu);
        setup_vcpu_execution_controls(vcpu);
        
        vcpu->thread = create_kernel_thread(vcpu_execution_thread, vcpu, "vcpu");
    }
}

void vcpu_execution_thread(void* arg) {
    vcpu_t* vcpu = (vcpu_t*)arg;
    
    while (vcpu->state != VCPU_STATE_DESTROYED) {
        if (vcpu->state == VCPU_STATE_RUNNING) {
            vm_entry_result_t result = execute_guest_code(vcpu);
            
            switch (result.exit_reason) {
                case VM_EXIT_IO_INSTRUCTION:
                    handle_io_exit(vcpu, &result);
                    break;
                case VM_EXIT_MSR_READ:
                case VM_EXIT_MSR_WRITE:
                    handle_msr_exit(vcpu, &result);
                    break;
                case VM_EXIT_EPT_VIOLATION:
                    handle_ept_violation(vcpu, &result);
                    break;
                case VM_EXIT_INTERRUPT:
                    handle_interrupt_exit(vcpu, &result);
                    break;
                case VM_EXIT_CPUID:
                    handle_cpuid_exit(vcpu, &result);
                    break;
                default:
                    handle_generic_vm_exit(vcpu, &result);
                    break;
            }
        } else {
            schedule_yield();
        }
    }
}

int create_container_namespaces(container_t* container) {
    container->namespaces.pid_ns = create_pid_namespace();
    container->namespaces.net_ns = create_network_namespace();
    container->namespaces.mount_ns = create_mount_namespace();
    container->namespaces.user_ns = create_user_namespace();
    container->namespaces.ipc_ns = create_ipc_namespace();
    container->namespaces.uts_ns = create_uts_namespace();
    
    if (!container->namespaces.pid_ns || !container->namespaces.net_ns ||
        !container->namespaces.mount_ns || !container->namespaces.user_ns ||
        !container->namespaces.ipc_ns || !container->namespaces.uts_ns) {
        return -1;
    }
    
    return 0;
}

int setup_container_cgroups(container_t* container) {
    char cgroup_path[256];
    snprintf(cgroup_path, sizeof(cgroup_path), "/sys/fs/cgroup/dpmv-containers/%s", 
             container->name);
    
    container->cgroups.memory_cgroup = create_memory_cgroup(cgroup_path, 
                                                           container->memory_limit);
    container->cgroups.cpu_cgroup = create_cpu_cgroup(cgroup_path, 
                                                      container->cpu_limit);
    container->cgroups.pids_cgroup = create_pids_cgroup(cgroup_path, 
                                                        MAX_CONTAINER_PROCESSES);
    
    if (!container->cgroups.memory_cgroup || !container->cgroups.cpu_cgroup ||
        !container->cgroups.pids_cgroup) {
        return -1;
    }
    
    return 0;
}

int setup_container_filesystem(container_t* container, container_config_t* config) {
    char container_root[256];
    snprintf(container_root, sizeof(container_root), "/var/lib/dpmv-containers/%s", 
             container->name);
    
    if (create_directory_recursive(container_root) != 0) {
        return -1;
    }
    
    if (setup_overlay_filesystem(container, container_root, config->image) != 0) {
        return -1;
    }
    
    if (setup_container_bind_mounts(container, config) != 0) {
        return -1;
    }
    
    strncpy(container->rootfs_path, container_root, sizeof(container->rootfs_path) - 1);
    
    return 0;
}

void list_virtual_machines(void) {
    printf("Virtual Machines (%d):\n", vm_count);
    printf("%-5s %-20s %-10s %-8s %-12s %-20s\n", 
           "ID", "Name", "State", "vCPUs", "Memory", "Uptime");
    printf("%-5s %-20s %-10s %-8s %-12s %-20s\n", 
           "--", "----", "-----", "-----", "------", "------");
    
    for (uint32_t i = 0; i < vm_count; i++) {
        virtual_machine_t* vm = &virtual_machines[i];
        
        uint64_t uptime = 0;
        if (vm->state == VM_STATE_RUNNING && vm->start_time > 0) {
            uptime = get_current_timestamp() - vm->start_time;
        }
        
        printf("%-5d %-20s %-10s %-8d %-12s %-20s\n",
               vm->id, vm->name, vm_state_to_string(vm->state),
               vm->vcpus, format_size(vm->memory_size), 
               format_uptime(uptime));
    }
}

void list_containers(void) {
    printf("Containers (%d):\n", container_count);
    printf("%-5s %-20s %-20s %-10s %-12s %-20s\n", 
           "ID", "Name", "Image", "State", "Memory", "Uptime");
    printf("%-5s %-20s %-20s %-10s %-12s %-20s\n", 
           "--", "----", "-----", "-----", "------", "------");
    
    for (uint32_t i = 0; i < container_count; i++) {
        container_t* container = &containers[i];
        
        uint64_t uptime = 0;
        if (container->state == CONTAINER_STATE_RUNNING && container->start_time > 0) {
            uptime = get_current_timestamp() - container->start_time;
        }
        
        printf("%-5d %-20s %-20s %-10s %-12s %-20s\n",
               container->id, container->name, container->image,
               container_state_to_string(container->state),
               format_size(container->memory_limit), 
               format_uptime(uptime));
    }
}

void show_virtualization_stats(void) {
    printf("Don Pedrick College OS - Virtualization Statistics\n");
    printf("Developed by Dineth Nethsara | Support: +94741566800\n");
    printf("================================================\n");
    
    printf("Hypervisor: %s v%d.%d (%s)\n", 
           hypervisor.name, hypervisor.version_major, hypervisor.version_minor,
           hypervisor.type == HYPERVISOR_HARDWARE ? "Hardware" : "Software");
    
    printf("Capabilities:\n");
    printf("  Hardware Virtualization: %s\n", 
           virt_manager.hardware_vt_support ? "Yes" : "No");
    printf("  Nested Virtualization: %s\n", 
           virt_manager.nested_virtualization ? "Yes" : "No");
    printf("  IOMMU Support: %s\n", 
           virt_manager.iommu_support ? "Yes" : "No");
    printf("  SR-IOV Support: %s\n", 
           virt_manager.sr_iov_support ? "Yes" : "No");
    
    printf("\nVirtual Machines: %d/%d\n", vm_count, MAX_VIRTUAL_MACHINES);
    printf("Containers: %d/%d\n", container_count, MAX_CONTAINERS);
    
    uint32_t running_vms = 0, running_containers = 0;
    uint64_t total_vm_memory = 0, total_container_memory = 0;
    
    for (uint32_t i = 0; i < vm_count; i++) {
        if (virtual_machines[i].state == VM_STATE_RUNNING) {
            running_vms++;
            total_vm_memory += virtual_machines[i].memory_size;
        }
    }
    
    for (uint32_t i = 0; i < container_count; i++) {
        if (containers[i].state == CONTAINER_STATE_RUNNING) {
            running_containers++;
            total_container_memory += containers[i].memory_limit;
        }
    }
    
    printf("Running VMs: %d\n", running_vms);
    printf("Running Containers: %d\n", running_containers);
    printf("Total VM Memory: %s\n", format_size(total_vm_memory));
    printf("Total Container Memory: %s\n", format_size(total_container_memory));
}

const char* vm_state_to_string(vm_state_t state) {
    switch (state) {
        case VM_STATE_CREATED: return "Created";
        case VM_STATE_RUNNING: return "Running";
        case VM_STATE_PAUSED: return "Paused";
        case VM_STATE_STOPPED: return "Stopped";
        case VM_STATE_SUSPENDED: return "Suspended";
        case VM_STATE_ERROR: return "Error";
        default: return "Unknown";
    }
}

const char* container_state_to_string(container_state_t state) {
    switch (state) {
        case CONTAINER_STATE_CREATED: return "Created";
        case CONTAINER_STATE_RUNNING: return "Running";
        case CONTAINER_STATE_PAUSED: return "Paused";
        case CONTAINER_STATE_STOPPED: return "Stopped";
        case CONTAINER_STATE_ERROR: return "Error";
        default: return "Unknown";
    }
}

void cleanup_virtualization_system(void) {
    for (uint32_t i = 0; i < vm_count; i++) {
        if (virtual_machines[i].state == VM_STATE_RUNNING) {
            stop_virtual_machine(i);
        }
        destroy_virtual_machine(i);
    }
    
    for (uint32_t i = 0; i < container_count; i++) {
        if (containers[i].state == CONTAINER_STATE_RUNNING) {
            stop_container(i);
        }
        destroy_container(i);
    }
    
    cleanup_hypervisor();
    cleanup_container_runtime();
    
    printf("Virtualization system cleaned up\n");
}
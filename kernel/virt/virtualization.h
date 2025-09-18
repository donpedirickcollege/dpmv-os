#ifndef VIRTUALIZATION_H
#define VIRTUALIZATION_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_VIRTUAL_MACHINES 256
#define MAX_CONTAINERS 1024
#define MAX_VCPUS_PER_VM 64
#define MAX_CONTAINER_PROCESSES 1024
#define VM_INVALID_ID 0xFFFFFFFF
#define CONTAINER_INVALID_ID 0xFFFFFFFF

typedef enum {
    HYPERVISOR_HARDWARE,
    HYPERVISOR_SOFTWARE
} hypervisor_type_t;

typedef enum {
    VM_STATE_CREATED,
    VM_STATE_RUNNING,
    VM_STATE_PAUSED,
    VM_STATE_STOPPED,
    VM_STATE_SUSPENDED,
    VM_STATE_ERROR
} vm_state_t;

typedef enum {
    CONTAINER_STATE_CREATED,
    CONTAINER_STATE_RUNNING,
    CONTAINER_STATE_PAUSED,
    CONTAINER_STATE_STOPPED,
    CONTAINER_STATE_ERROR
} container_state_t;

typedef enum {
    VCPU_STATE_CREATED,
    VCPU_STATE_RUNNING,
    VCPU_STATE_PAUSED,
    VCPU_STATE_STOPPED,
    VCPU_STATE_DESTROYED
} vcpu_state_t;

typedef enum {
    VM_EXIT_EXTERNAL_INTERRUPT = 1,
    VM_EXIT_NMI = 2,
    VM_EXIT_INIT = 3,
    VM_EXIT_SIPI = 4,
    VM_EXIT_IO_INSTRUCTION = 30,
    VM_EXIT_MSR_READ = 31,
    VM_EXIT_MSR_WRITE = 32,
    VM_EXIT_EPT_VIOLATION = 48,
    VM_EXIT_INTERRUPT = 1,
    VM_EXIT_CPUID = 10
} vm_exit_reason_t;

typedef struct {
    char name[64];
    uint32_t vcpus;
    uint64_t memory_size;
    uint64_t disk_size;
    char boot_device[32];
    char network_config[256];
    bool enable_nested_vt;
    bool enable_iommu;
    char firmware_path[256];
} vm_config_t;

typedef struct {
    char name[64];
    char image[128];
    uint64_t memory_limit;
    uint32_t cpu_limit;
    char network_mode[32];
    char volumes[8][256];
    uint32_t volume_count;
    char environment[32][256];
    uint32_t env_count;
    bool privileged;
    char user[32];
    char working_dir[256];
    char command[512];
} container_config_t;

typedef struct {
    vm_exit_reason_t exit_reason;
    uint64_t exit_qualification;
    uint64_t guest_linear_address;
    uint64_t guest_physical_address;
    uint32_t instruction_length;
    uint32_t instruction_info;
} vm_entry_result_t;

typedef struct vcpu_t {
    uint32_t id;
    vcpu_state_t state;
    struct virtual_machine_t* vm;
    
    void* vmcs_region;
    uint64_t host_rsp;
    uint64_t host_rip;
    
    uint64_t guest_rax;
    uint64_t guest_rbx;
    uint64_t guest_rcx;
    uint64_t guest_rdx;
    uint64_t guest_rsi;
    uint64_t guest_rdi;
    uint64_t guest_rsp;
    uint64_t guest_rbp;
    uint64_t guest_rip;
    uint64_t guest_rflags;
    
    uint64_t guest_cr0;
    uint64_t guest_cr3;
    uint64_t guest_cr4;
    
    uint32_t* thread;
} vcpu_t;

typedef struct {
    uint32_t* memory_cgroup;
    uint32_t* cpu_cgroup;
    uint32_t* pids_cgroup;
    uint32_t* net_cgroup;
    uint32_t* blkio_cgroup;
} container_cgroups_t;

typedef struct {
    uint32_t* pid_ns;
    uint32_t* net_ns;
    uint32_t* mount_ns;
    uint32_t* user_ns;
    uint32_t* ipc_ns;
    uint32_t* uts_ns;
} container_namespaces_t;

typedef struct virtual_machine_t {
    uint32_t id;
    char name[64];
    vm_state_t state;
    
    uint32_t vcpus;
    uint64_t memory_size;
    uint64_t disk_size;
    
    void* guest_physical_memory;
    void* ept_root;
    
    vcpu_t vcpu_list[MAX_VCPUS_PER_VM];
    
    char disk_image_path[256];
    char network_interface[32];
    
    uint64_t creation_time;
    uint64_t start_time;
    uint64_t cpu_time;
    
    bool paravirtualization_enabled;
    bool nested_vt_enabled;
    bool iommu_enabled;
} virtual_machine_t;

typedef struct {
    uint32_t id;
    char name[64];
    char image[128];
    container_state_t state;
    
    uint64_t memory_limit;
    uint32_t cpu_limit;
    
    container_cgroups_t cgroups;
    container_namespaces_t namespaces;
    
    char rootfs_path[256];
    uint32_t main_process_pid;
    
    uint64_t creation_time;
    uint64_t start_time;
    uint64_t cpu_time;
    uint64_t memory_usage;
    
    bool privileged;
    char user[32];
    char working_dir[256];
} container_t;

typedef struct {
    hypervisor_type_t type;
    char name[64];
    uint8_t version_major;
    uint8_t version_minor;
    bool active;
    
    uint32_t total_vm_exits;
    uint64_t total_execution_time;
} hypervisor_t;

typedef struct {
    char system_name[64];
    uint8_t version_major;
    uint8_t version_minor;
    bool initialized;
    
    bool hardware_vt_support;
    bool nested_virtualization;
    bool iommu_support;
    bool sr_iov_support;
    
    uint32_t max_vcpus;
    uint64_t max_memory;
    
    uint32_t active_vms;
    uint32_t active_containers;
    uint64_t total_vm_memory;
    uint64_t total_container_memory;
} virtualization_manager_t;

void init_virtualization_system(void);
void cleanup_virtualization_system(void);

void detect_virtualization_capabilities(void);
void initialize_hypervisor(void);
void setup_container_runtime(void);
void create_virtual_network_infrastructure(void);
void setup_storage_virtualization(void);

bool check_hardware_virtualization(void);
bool check_nested_virtualization(void);
bool check_iommu_support(void);
bool check_sr_iov_support(void);
uint32_t get_max_vcpus(void);
uint64_t get_max_guest_memory(void);

void enable_hardware_virtualization(void);
void initialize_iommu(void);
void setup_vmcs_regions(void);
void initialize_ept_tables(void);
void setup_interrupt_virtualization(void);
void create_hypervisor_threads(void);
void cleanup_hypervisor(void);

uint32_t create_virtual_machine(vm_config_t* config);
int start_virtual_machine(uint32_t vm_id);
int stop_virtual_machine(uint32_t vm_id);
int pause_virtual_machine(uint32_t vm_id);
int resume_virtual_machine(uint32_t vm_id);
int destroy_virtual_machine(uint32_t vm_id);

int allocate_vm_memory(virtual_machine_t* vm);
void free_vm_memory(virtual_machine_t* vm);
int create_vm_disk(virtual_machine_t* vm, vm_config_t* config);
void setup_vm_vcpus(virtual_machine_t* vm);
void create_vm_network_interface(virtual_machine_t* vm, vm_config_t* config);
void initialize_vm_devices(virtual_machine_t* vm, vm_config_t* config);

int load_vm_firmware(virtual_machine_t* vm);
int setup_vm_execution_context(virtual_machine_t* vm);
void cleanup_vm_execution_context(virtual_machine_t* vm);
void create_vm_thread(virtual_machine_t* vm);
void send_shutdown_signal_to_vm(virtual_machine_t* vm);
void force_stop_vm(virtual_machine_t* vm);

void suspend_vm_vcpus(virtual_machine_t* vm);
void resume_vm_vcpus(virtual_machine_t* vm);

void* create_ept_page_table(virtual_machine_t* vm);
void map_guest_memory_to_ept(virtual_machine_t* vm);
void allocate_vmcs_region(vcpu_t* vcpu);
void initialize_vcpu_registers(vcpu_t* vcpu);
void setup_vcpu_execution_controls(vcpu_t* vcpu);

void vcpu_execution_thread(void* arg);
vm_entry_result_t execute_guest_code(vcpu_t* vcpu);

void handle_io_exit(vcpu_t* vcpu, vm_entry_result_t* result);
void handle_msr_exit(vcpu_t* vcpu, vm_entry_result_t* result);
void handle_ept_violation(vcpu_t* vcpu, vm_entry_result_t* result);
void handle_interrupt_exit(vcpu_t* vcpu, vm_entry_result_t* result);
void handle_cpuid_exit(vcpu_t* vcpu, vm_entry_result_t* result);
void handle_generic_vm_exit(vcpu_t* vcpu, vm_entry_result_t* result);

uint32_t create_container(container_config_t* config);
int start_container(uint32_t container_id);
int stop_container(uint32_t container_id);
int pause_container(uint32_t container_id);
int resume_container(uint32_t container_id);
int destroy_container(uint32_t container_id);

void initialize_cgroups(void);
void setup_namespaces(void);
void initialize_overlay_filesystem(void);
void create_container_network(void);
void setup_seccomp_filters(void);
void cleanup_container_runtime(void);

int create_container_namespaces(container_t* container);
void cleanup_container_namespaces(container_t* container);
int setup_container_cgroups(container_t* container);
void cleanup_container_cgroups(container_t* container);
int setup_container_filesystem(container_t* container, container_config_t* config);
void setup_container_network(container_t* container, container_config_t* config);
void apply_container_security_policies(container_t* container, container_config_t* config);

int prepare_container_environment(container_t* container);
void cleanup_container_environment(container_t* container);
int spawn_container_process(container_t* container);
void send_signal_to_container_process(container_t* container, int signal);

uint32_t* create_pid_namespace(void);
uint32_t* create_network_namespace(void);
uint32_t* create_mount_namespace(void);
uint32_t* create_user_namespace(void);
uint32_t* create_ipc_namespace(void);
uint32_t* create_uts_namespace(void);

uint32_t* create_memory_cgroup(const char* path, uint64_t limit);
uint32_t* create_cpu_cgroup(const char* path, uint32_t limit);
uint32_t* create_pids_cgroup(const char* path, uint32_t limit);

int create_directory_recursive(const char* path);
int setup_overlay_filesystem(container_t* container, const char* container_root, const char* image);
int setup_container_bind_mounts(container_t* container, container_config_t* config);

void list_virtual_machines(void);
void list_containers(void);
void show_vm_info(uint32_t vm_id);
void show_container_info(uint32_t container_id);
void show_virtualization_stats(void);

const char* vm_state_to_string(vm_state_t state);
const char* container_state_to_string(container_state_t state);
const char* format_uptime(uint64_t uptime);
const char* format_size(uint64_t bytes);
uint64_t get_current_timestamp(void);

void* allocate_contiguous_memory(uint64_t size);
void free_contiguous_memory(void* ptr, uint64_t size);
uint32_t* create_kernel_thread(void (*func)(void*), void* arg, const char* name);

#define SIGTERM 15
#define SIGKILL 9

#endif
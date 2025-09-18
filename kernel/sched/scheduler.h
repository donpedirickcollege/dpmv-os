#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include <stdbool.h>
#include "security.h"

#define MAX_PROCESSES 256
#define QUANTUM_SIZE 10
#define STACK_SIZE 8192

typedef enum {
    PROCESS_UNUSED = 0,
    PROCESS_READY = 1,
    PROCESS_RUNNING = 2,
    PROCESS_BLOCKED = 3,
    PROCESS_TERMINATED = 4
} process_state_t;

typedef enum {
    PRIORITY_IDLE = 0,
    PRIORITY_LOW = 1,
    PRIORITY_NORMAL = 2,
    PRIORITY_HIGH = 3,
    PRIORITY_REALTIME = 4
} priority_level_t;

typedef enum {
    BLOCK_NONE = 0,
    BLOCK_IO = 1,
    BLOCK_SEMAPHORE = 2,
    BLOCK_MUTEX = 3,
    BLOCK_SLEEP = 4,
    BLOCK_WAIT_PID = 5
} block_reason_t;

typedef struct {
    uint32_t eax, ebx, ecx, edx;
    uint32_t esi, edi, esp, ebp;
    uint32_t eip, eflags;
    uint32_t cs, ds, es, fs, gs, ss;
} cpu_state_t;

typedef struct process {
    uint32_t pid;
    char name[32];
    process_state_t state;
    priority_level_t priority;
    privilege_level_t privilege;
    
    void* entry_point;
    void* stack_base;
    uint32_t stack_size;
    
    cpu_state_t cpu_state;
    void* page_directory;
    security_domain_t* security_domain;
    
    uint64_t cpu_time;
    uint64_t last_scheduled;
    uint32_t memory_usage;
    
    block_reason_t block_reason;
    bool quantum_expired;
    
    struct process* parent;
    struct process* children[32];
    uint32_t child_count;
} process_t;

typedef struct task_node {
    process_t* process;
    struct task_node* next;
} task_node_t;

typedef struct {
    task_node_t* head;
    task_node_t* tail;
    uint32_t count;
} task_queue_t;

void init_scheduler(void);
process_t* create_process(void* entry_point, const char* name, privilege_level_t privilege);
void terminate_process(uint32_t pid);
void block_process(uint32_t pid, block_reason_t reason);
void unblock_process(uint32_t pid);

void schedule(void);
void switch_to_process(process_t* proc);
process_t* get_current_process(void);
process_t* get_process_by_pid(uint32_t pid);

void update_process_priority(uint32_t pid, priority_level_t priority);

void enqueue_process(task_queue_t* queue, process_t* proc);
process_t* dequeue_process(task_queue_t* queue);
void enqueue_process_priority(task_queue_t* queue, process_t* proc);

void remove_from_queues(process_t* proc);
void remove_from_ready_queue(process_t* proc);
void remove_from_waiting_queue(process_t* proc);

int find_free_process_slot(void);

void setup_process_memory(process_t* proc);
void setup_process_stack(process_t* proc);
void cleanup_process_memory(process_t* proc);
void cleanup_process_resources(process_t* proc);

void load_process_context(process_t* proc);
void save_process_context(process_t* proc);
void switch_address_space(void* page_directory);

void create_idle_process(void);
void run_idle_process(void);

void setup_timer_interrupt(void);
void timer_interrupt_handler(void);
void update_process_times(void);
void check_quantum_expiry(void);

#endif
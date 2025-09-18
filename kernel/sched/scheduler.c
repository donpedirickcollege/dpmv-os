#include "scheduler.h"
#include "kernel.h"
#include "memory.h"
#include "security.h"

static process_t processes[MAX_PROCESSES];
static task_queue_t ready_queue;
static task_queue_t waiting_queue;
static uint32_t current_pid = 0;
static uint32_t next_pid = 1;
static uint64_t system_ticks = 0;

void init_scheduler(void) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = 0;
        processes[i].state = PROCESS_UNUSED;
    }
    
    ready_queue.head = NULL;
    ready_queue.tail = NULL;
    ready_queue.count = 0;
    
    waiting_queue.head = NULL;
    waiting_queue.tail = NULL;
    waiting_queue.count = 0;
    
    create_idle_process();
    setup_timer_interrupt();
}

process_t* create_process(void* entry_point, const char* name, privilege_level_t privilege) {
    int slot = find_free_process_slot();
    if (slot == -1) return NULL;
    
    process_t* proc = &processes[slot];
    proc->pid = next_pid++;
    proc->state = PROCESS_READY;
    proc->priority = PRIORITY_NORMAL;
    proc->privilege = privilege;
    proc->entry_point = entry_point;
    proc->cpu_time = 0;
    proc->memory_usage = 0;
    
    for (int i = 0; i < 32 && name[i]; i++) {
        proc->name[i] = name[i];
    }
    
    proc->security_domain = create_security_domain(privilege);
    if (!proc->security_domain) {
        proc->state = PROCESS_UNUSED;
        return NULL;
    }
    
    setup_process_memory(proc);
    setup_process_stack(proc);
    
    enqueue_process(&ready_queue, proc);
    
    return proc;
}

void schedule(void) {
    if (ready_queue.count == 0) {
        run_idle_process();
        return;
    }
    
    process_t* current = get_current_process();
    process_t* next = dequeue_process(&ready_queue);
    
    if (current && current->state == PROCESS_RUNNING) {
        current->state = PROCESS_READY;
        current->cpu_time += QUANTUM_SIZE;
        enqueue_process(&ready_queue, current);
    }
    
    if (next) {
        switch_to_process(next);
    }
}

void switch_to_process(process_t* proc) {
    if (!proc || proc->state == PROCESS_UNUSED) return;
    
    current_pid = proc->pid;
    proc->state = PROCESS_RUNNING;
    proc->last_scheduled = system_ticks;
    
    switch_security_domain(proc->security_domain->id);
    
    load_process_context(proc);
    
    switch_address_space(proc->page_directory);
}

process_t* get_current_process(void) {
    if (current_pid == 0) return NULL;
    
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == current_pid) {
            return &processes[i];
        }
    }
    return NULL;
}

void terminate_process(uint32_t pid) {
    process_t* proc = get_process_by_pid(pid);
    if (!proc) return;
    
    proc->state = PROCESS_TERMINATED;
    
    cleanup_process_memory(proc);
    cleanup_process_resources(proc);
    
    if (proc->security_domain) {
        proc->security_domain->active = false;
    }
    
    remove_from_queues(proc);
    
    proc->state = PROCESS_UNUSED;
    proc->pid = 0;
    
    if (current_pid == pid) {
        schedule();
    }
}

void block_process(uint32_t pid, block_reason_t reason) {
    process_t* proc = get_process_by_pid(pid);
    if (!proc) return;
    
    proc->state = PROCESS_BLOCKED;
    proc->block_reason = reason;
    
    remove_from_ready_queue(proc);
    enqueue_process(&waiting_queue, proc);
    
    if (current_pid == pid) {
        schedule();
    }
}

void unblock_process(uint32_t pid) {
    process_t* proc = get_process_by_pid(pid);
    if (!proc || proc->state != PROCESS_BLOCKED) return;
    
    proc->state = PROCESS_READY;
    proc->block_reason = BLOCK_NONE;
    
    remove_from_waiting_queue(proc);
    enqueue_process(&ready_queue, proc);
}

void update_process_priority(uint32_t pid, priority_level_t priority) {
    process_t* proc = get_process_by_pid(pid);
    if (!proc) return;
    
    proc->priority = priority;
    
    if (proc->state == PROCESS_READY) {
        remove_from_ready_queue(proc);
        enqueue_process_priority(&ready_queue, proc);
    }
}

process_t* get_process_by_pid(uint32_t pid) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid && processes[i].state != PROCESS_UNUSED) {
            return &processes[i];
        }
    }
    return NULL;
}

int find_free_process_slot(void) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].state == PROCESS_UNUSED) {
            return i;
        }
    }
    return -1;
}

void enqueue_process(task_queue_t* queue, process_t* proc) {
    task_node_t* node = kmalloc(sizeof(task_node_t));
    node->process = proc;
    node->next = NULL;
    
    if (queue->tail) {
        queue->tail->next = node;
    } else {
        queue->head = node;
    }
    
    queue->tail = node;
    queue->count++;
}

process_t* dequeue_process(task_queue_t* queue) {
    if (!queue->head) return NULL;
    
    task_node_t* node = queue->head;
    process_t* proc = node->process;
    
    queue->head = node->next;
    if (!queue->head) {
        queue->tail = NULL;
    }
    
    queue->count--;
    kfree(node);
    
    return proc;
}

void timer_interrupt_handler(void) {
    system_ticks++;
    
    update_process_times();
    check_quantum_expiry();
    
    schedule();
}

void update_process_times(void) {
    process_t* current = get_current_process();
    if (current) {
        current->cpu_time++;
    }
}

void check_quantum_expiry(void) {
    process_t* current = get_current_process();
    if (!current) return;
    
    uint64_t time_slice = system_ticks - current->last_scheduled;
    if (time_slice >= QUANTUM_SIZE) {
        current->quantum_expired = true;
    }
}
#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define KERNEL_VERSION "0.1-test"
#define KERNEL_NAME "Don Pedrick College OS (DPMV OS)"
#define DEVELOPER "Dineth Nethsara"
#define SUPPORT_CONTACT "+94741566800"
#define DOMAIN "donpedrickcollege.tech"

#define VGA_COLOR_BLACK 0
#define VGA_COLOR_BLUE 1
#define VGA_COLOR_GREEN 2
#define VGA_COLOR_CYAN 3
#define VGA_COLOR_RED 4
#define VGA_COLOR_MAGENTA 5
#define VGA_COLOR_BROWN 6
#define VGA_COLOR_LIGHT_GREY 7
#define VGA_COLOR_DARK_GREY 8
#define VGA_COLOR_LIGHT_BLUE 9
#define VGA_COLOR_LIGHT_GREEN 10
#define VGA_COLOR_LIGHT_CYAN 11
#define VGA_COLOR_LIGHT_RED 12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_LIGHT_BROWN 14
#define VGA_COLOR_WHITE 15

#define ISOLATION_BASIC 0
#define ISOLATION_STANDARD 1
#define ISOLATION_HYPERVISOR 2

struct kernel_info {
    uint32_t version;
    uint32_t build;
    uint64_t memory_size;
    uint32_t cpu_count;
    bool security_enabled;
    bool hypervisor_enabled;
};

struct security_context {
    uint32_t isolation_level;
    uint32_t security_domains;
    uint32_t penetration_tools;
    bool threat_monitoring_active;
    bool zero_trust_enabled;
};

void kernel_main(uint32_t magic, uint32_t addr);
void print_boot_banner(void);
void kernel_panic(const char* message);

void init_terminal(void);
void init_gdt(void);
void init_idt(void);
void init_paging(void);
void init_heap(void);
void init_security_framework(void);
void init_hypervisor(void);
void init_drivers(void);
void init_filesystem(void);
void init_glassmorphic_ui(void);
void init_scheduler(void);
void init_syscalls(void);

void load_init_process(void);
void enable_interrupts(void);
void disable_interrupts(void);
void schedule(void);
void halt_cpu(void);

void set_color(uint8_t fg, uint8_t bg);
void printf(const char* format, ...);

bool check_virtualization_support(void);
void setup_vmx(void);
void create_security_domains(void);
void enable_domain_isolation(void);
void enable_hardware_security(void);
void init_secure_boot_chain(void);
void start_threat_monitoring(void);
void configure_zero_trust_network(void);

bool init_graphics_driver(void);
void setup_framebuffer(void);
void init_window_manager(void);
void load_glassmorphic_renderer(void);
void start_animation_engine(void);

#endif
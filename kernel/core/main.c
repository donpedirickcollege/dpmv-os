#include "kernel.h"
#include "memory.h"
#include "security.h"
#include "ui.h"
#include "drivers.h"
#include "windows11_ui.h"
#include "applications.h"
#include "sound_system.h"
#include "theme_system.h"
#include "interrupts.h"
#include "syscalls.h"
#include "network.h"
#include "../userspace/shell/shell.h"

static struct kernel_info kinfo;
static struct security_context sec_ctx;

void kernel_main(uint32_t magic, uint32_t addr) {
    init_terminal();
    
    print_boot_banner();
    
    if (magic != 0x2BADB002) {
        kernel_panic("Invalid multiboot magic number");
    }
    
    init_gdt();
    init_idt();
    init_paging();
    init_heap();
    init_syscalls();
    init_network_stack();
    
    init_security_framework();
    init_hypervisor();
    
    init_drivers();
    init_filesystem();
    
    init_sound_system();
    init_theme_system();
    init_glassmorphic_ui();
    init_windows11_desktop();
    init_system_applications();
    
    init_scheduler();
    init_syscalls();
    
    load_init_process();
    init_shell();
    shell_main_loop();
    
    enable_interrupts();
    
    while(1) {
        schedule();
        halt_cpu();
    }
}

void print_boot_banner(void) {
    set_color(VGA_COLOR_LIGHT_BLUE, VGA_COLOR_BLACK);
    printf("Don Pedrick College OS (DPMV OS v0.1 test)\n");
    printf("Developed by Dineth Nethsara\n");
    printf("donpedrickcollege.tech | +94741566800\n\n");
    
    set_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    printf("Initializing advanced security framework...\n");
    printf("Loading Windows 11-style glassmorphic UI system...\n");
    printf("Initializing 600+ penetration testing tools...\n");
    printf("Starting advanced audio system...\n");
    printf("Loading dynamic theme system...\n");
    printf("Starting hypervisor isolation...\n");
}

void kernel_panic(const char* message) {
    set_color(VGA_COLOR_WHITE, VGA_COLOR_RED);
    printf("\nKERNEL PANIC: %s\n", message);
    printf("Don Pedrick College OS has encountered a fatal error.\n");
    printf("Contact support: +94741566800\n");
    
    disable_interrupts();
    while(1) {
        halt_cpu();
    }
}

void init_security_framework(void) {
    sec_ctx.isolation_level = ISOLATION_HYPERVISOR;
    sec_ctx.security_domains = 16;
    sec_ctx.penetration_tools = 600;
    
    enable_hardware_security();
    init_secure_boot_chain();
    start_threat_monitoring();
    configure_zero_trust_network();
}

void init_hypervisor(void) {
    if (!check_virtualization_support()) {
        kernel_panic("Hypervisor requires virtualization support");
    }
    
    setup_vmx();
    create_security_domains();
    enable_domain_isolation();
}

void init_glassmorphic_ui(void) {
    if (!init_graphics_driver()) {
        kernel_panic("Failed to initialize graphics");
    }
    
    setup_framebuffer();
    init_window_manager();
    load_glassmorphic_renderer();
    start_animation_engine();
}
#include "interrupts.h"
#include "kernel.h"
#include "memory.h"

static idt_entry_t idt[256];
static idt_ptr_t idt_ptr;
static interrupt_handler_t interrupt_handlers[256];

void init_idt(void) {
    idt_ptr.limit = sizeof(idt_entry_t) * 256 - 1;
    idt_ptr.base = (uint32_t)&idt;
    
    memset(&idt, 0, sizeof(idt_entry_t) * 256);
    memset(&interrupt_handlers, 0, sizeof(interrupt_handler_t) * 256);
    
    setup_exception_handlers();
    setup_irq_handlers();
    
    load_idt((uint32_t)&idt_ptr);
    enable_interrupts();
}

void setup_exception_handlers(void) {
    set_idt_gate(0, (uint32_t)isr0, 0x08, 0x8E);
    set_idt_gate(1, (uint32_t)isr1, 0x08, 0x8E);
    set_idt_gate(2, (uint32_t)isr2, 0x08, 0x8E);
    set_idt_gate(3, (uint32_t)isr3, 0x08, 0x8E);
    set_idt_gate(4, (uint32_t)isr4, 0x08, 0x8E);
    set_idt_gate(5, (uint32_t)isr5, 0x08, 0x8E);
    set_idt_gate(6, (uint32_t)isr6, 0x08, 0x8E);
    set_idt_gate(7, (uint32_t)isr7, 0x08, 0x8E);
    set_idt_gate(8, (uint32_t)isr8, 0x08, 0x8E);
    set_idt_gate(9, (uint32_t)isr9, 0x08, 0x8E);
    set_idt_gate(10, (uint32_t)isr10, 0x08, 0x8E);
    set_idt_gate(11, (uint32_t)isr11, 0x08, 0x8E);
    set_idt_gate(12, (uint32_t)isr12, 0x08, 0x8E);
    set_idt_gate(13, (uint32_t)isr13, 0x08, 0x8E);
    set_idt_gate(14, (uint32_t)isr14, 0x08, 0x8E);
    set_idt_gate(15, (uint32_t)isr15, 0x08, 0x8E);
    set_idt_gate(16, (uint32_t)isr16, 0x08, 0x8E);
    set_idt_gate(17, (uint32_t)isr17, 0x08, 0x8E);
    set_idt_gate(18, (uint32_t)isr18, 0x08, 0x8E);
    set_idt_gate(19, (uint32_t)isr19, 0x08, 0x8E);
    set_idt_gate(20, (uint32_t)isr20, 0x08, 0x8E);
    set_idt_gate(21, (uint32_t)isr21, 0x08, 0x8E);
    set_idt_gate(22, (uint32_t)isr22, 0x08, 0x8E);
    set_idt_gate(23, (uint32_t)isr23, 0x08, 0x8E);
    set_idt_gate(24, (uint32_t)isr24, 0x08, 0x8E);
    set_idt_gate(25, (uint32_t)isr25, 0x08, 0x8E);
    set_idt_gate(26, (uint32_t)isr26, 0x08, 0x8E);
    set_idt_gate(27, (uint32_t)isr27, 0x08, 0x8E);
    set_idt_gate(28, (uint32_t)isr28, 0x08, 0x8E);
    set_idt_gate(29, (uint32_t)isr29, 0x08, 0x8E);
    set_idt_gate(30, (uint32_t)isr30, 0x08, 0x8E);
    set_idt_gate(31, (uint32_t)isr31, 0x08, 0x8E);
}

void setup_irq_handlers(void) {
    remap_pic();
    
    set_idt_gate(32, (uint32_t)irq0, 0x08, 0x8E);
    set_idt_gate(33, (uint32_t)irq1, 0x08, 0x8E);
    set_idt_gate(34, (uint32_t)irq2, 0x08, 0x8E);
    set_idt_gate(35, (uint32_t)irq3, 0x08, 0x8E);
    set_idt_gate(36, (uint32_t)irq4, 0x08, 0x8E);
    set_idt_gate(37, (uint32_t)irq5, 0x08, 0x8E);
    set_idt_gate(38, (uint32_t)irq6, 0x08, 0x8E);
    set_idt_gate(39, (uint32_t)irq7, 0x08, 0x8E);
    set_idt_gate(40, (uint32_t)irq8, 0x08, 0x8E);
    set_idt_gate(41, (uint32_t)irq9, 0x08, 0x8E);
    set_idt_gate(42, (uint32_t)irq10, 0x08, 0x8E);
    set_idt_gate(43, (uint32_t)irq11, 0x08, 0x8E);
    set_idt_gate(44, (uint32_t)irq12, 0x08, 0x8E);
    set_idt_gate(45, (uint32_t)irq13, 0x08, 0x8E);
    set_idt_gate(46, (uint32_t)irq14, 0x08, 0x8E);
    set_idt_gate(47, (uint32_t)irq15, 0x08, 0x8E);
    
    register_interrupt_handler(32, timer_handler);
    register_interrupt_handler(33, keyboard_handler);
}

void set_idt_gate(uint8_t n, uint32_t handler, uint16_t sel, uint8_t flags) {
    idt[n].low_offset = handler & 0xFFFF;
    idt[n].sel = sel;
    idt[n].always0 = 0;
    idt[n].flags = flags;
    idt[n].high_offset = (handler >> 16) & 0xFFFF;
}

void register_interrupt_handler(uint8_t n, interrupt_handler_t handler) {
    interrupt_handlers[n] = handler;
}

void isr_handler(registers_t regs) {
    if (interrupt_handlers[regs.int_no] != 0) {
        interrupt_handlers[regs.int_no](regs);
    } else {
        printf("Unhandled interrupt: %d\n", regs.int_no);
        handle_exception(regs);
    }
}

void irq_handler(registers_t regs) {
    if (regs.int_no >= 40) {
        outb(0xA0, 0x20);
    }
    outb(0x20, 0x20);
    
    if (interrupt_handlers[regs.int_no] != 0) {
        interrupt_handlers[regs.int_no](regs);
    }
}

void handle_exception(registers_t regs) {
    const char* exception_messages[] = {
        "Division By Zero",
        "Debug",
        "Non Maskable Interrupt",
        "Breakpoint",
        "Into Detected Overflow",
        "Out of Bounds",
        "Invalid Opcode",
        "No Coprocessor",
        "Double Fault",
        "Coprocessor Segment Overrun",
        "Bad TSS",
        "Segment Not Present",
        "Stack Fault",
        "General Protection Fault",
        "Page Fault",
        "Unknown Interrupt",
        "Coprocessor Fault",
        "Alignment Check",
        "Machine Check",
        "SIMD Floating-Point Exception"
    };
    
    printf("\nEXCEPTION: %s\n", exception_messages[regs.int_no]);
    printf("Error Code: %d\n", regs.err_code);
    printf("EIP: 0x%x\n", regs.eip);
    printf("CS: 0x%x\n", regs.cs);
    printf("EFLAGS: 0x%x\n", regs.eflags);
    printf("ESP: 0x%x\n", regs.esp);
    printf("SS: 0x%x\n", regs.ss);
    
    if (regs.int_no == 14) {
        handle_page_fault(regs);
    }
    
    kernel_panic("Exception occurred");
}

void handle_page_fault(registers_t regs) {
    uint32_t faulting_address;
    asm volatile("mov %%cr2, %0" : "=r" (faulting_address));
    
    int present = !(regs.err_code & 0x1);
    int rw = regs.err_code & 0x2;
    int us = regs.err_code & 0x4;
    int reserved = regs.err_code & 0x8;
    
    printf("Page fault at 0x%x\n", faulting_address);
    printf("Present: %s, ", present ? "no" : "yes");
    printf("R/W: %s, ", rw ? "write" : "read");
    printf("U/S: %s, ", us ? "user" : "supervisor");
    printf("Reserved: %s\n", reserved ? "yes" : "no");
}

void timer_handler(registers_t regs) {
    static uint32_t tick = 0;
    tick++;
    
    if (tick % 100 == 0) {
        schedule();
    }
    
    update_system_time();
}

void keyboard_handler(registers_t regs) {
    uint8_t scancode = inb(0x60);
    
    if (scancode & 0x80) {
        handle_key_release(scancode & 0x7F);
    } else {
        handle_key_press(scancode);
    }
}

void handle_key_press(uint8_t scancode) {
    char key = scancode_to_char(scancode);
    if (key) {
        keyboard_buffer_put(key);
        
        if (desktop_env.widgets_panel.visible) {
            process_widget_input(key);
        } else if (start_menu.visible && start_menu.search_box.focused) {
            process_search_input(key);
        } else {
            process_desktop_input(key);
        }
    }
}

void handle_key_release(uint8_t scancode) {
    
}

void remap_pic(void) {
    outb(0x20, 0x11);
    outb(0xA0, 0x11);
    outb(0x21, 0x20);
    outb(0xA1, 0x28);
    outb(0x21, 0x04);
    outb(0xA1, 0x02);
    outb(0x21, 0x01);
    outb(0xA1, 0x01);
    outb(0x21, 0x0);
    outb(0xA1, 0x0);
}

char scancode_to_char(uint8_t scancode) {
    char scancode_map[] = {
        0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
        '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
        0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
        0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*',
        0, ' ', 0
    };
    
    if (scancode < sizeof(scancode_map)) {
        return scancode_map[scancode];
    }
    return 0;
}

void keyboard_buffer_put(char c) {
    
}

void process_widget_input(char key) {
    
}

void process_search_input(char key) {
    
}

void process_desktop_input(char key) {
    
}

void update_system_time(void) {
    
}
#include "isr.h"
#include "vga.h"
#include "io.h"

/* 256 handler fonksiyonu icin dizi */
static interrupt_handler_t interrupt_handlers[256];

/* CPU Exception isimleri */
static const char* exception_messages[] = {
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
    "Reserved", "Reserved", "Reserved", "Reserved", "Reserved",
    "Reserved", "Reserved", "Reserved", "Reserved", "Reserved",
    "Reserved", "Reserved", "Reserved"
};

/* Interrupt handler kaydet */
void register_interrupt_handler(uint8_t n, interrupt_handler_t handler) {
    interrupt_handlers[n] = handler;
}

/* CPU Exception handler (ISR 0-31) */
void isr_handler(struct registers* regs) {
    if (regs->int_no < 32) {
        vga_print_color("\n[HATA] Exception: ", vga_entry_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK));
        vga_print(exception_messages[regs->int_no]);
        vga_print("\nSistem durduruldu.\n");

        /* Sistemi durdur */
        for(;;) {
            __asm__ volatile ("hlt");
        }
    }
}

/* Donanim IRQ handler (IRQ 0-15 -> INT 32-47) */
void irq_handler(struct registers* regs) {
    /* Slave PIC'e EOI gonder (IRQ >= 8 ise) */
    if (regs->int_no >= 40) {
        outb(0xA0, 0x20);  /* Slave PIC EOI */
    }
    /* Master PIC'e her zaman EOI gonder */
    outb(0x20, 0x20);      /* Master PIC EOI */

    /* Kayitli handler varsa cagir */
    if (interrupt_handlers[regs->int_no] != 0) {
        interrupt_handlers[regs->int_no](regs);
    }
}

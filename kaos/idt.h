#ifndef IDT_H
#define IDT_H

#include "types.h"

/* ============================================
 * IDT Entry Yapisi (8 byte)
 *
 * Bir 32-bit adres IDT'nin beklediği formata
 * bit manipulasyonu ile sigdirilir:
 *   offset_low  = adres & 0xFFFF     (alt 16 bit)
 *   offset_high = (adres >> 16) & 0xFFFF (ust 16 bit)
 * ============================================ */
struct idt_entry {
    uint16_t offset_low;    /* Handler adresinin alt 16 biti */
    uint16_t selector;      /* Kernel code segment secici (0x08) */
    uint8_t  zero;          /* Her zaman 0 */
    uint8_t  type_attr;     /* Tip ve ozellik bitleri */
    uint16_t offset_high;   /* Handler adresinin ust 16 biti */
} __attribute__((packed));

/* IDT Pointer yapisi (lidt komutu icin) */
struct idt_ptr {
    uint16_t limit;         /* IDT boyutu - 1 */
    uint32_t base;          /* IDT baslangic adresi */
} __attribute__((packed));

/* IDT fonksiyonlari */
void idt_init(void);
void idt_set_gate(int num, uint32_t handler, uint16_t selector, uint8_t flags);

#endif /* IDT_H */

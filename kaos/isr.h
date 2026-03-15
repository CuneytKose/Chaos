#ifndef ISR_H
#define ISR_H

#include "types.h"

/* Register durumu yapisi - ISR/IRQ handler'a gecirilen */
struct registers {
    uint32_t ds;                                     /* Data segment */
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax; /* pusha tarafindan kaydedilir */
    uint32_t int_no, err_code;                        /* Kesme numarasi ve hata kodu */
    uint32_t eip, cs, eflags, useresp, ss;           /* Islemci tarafindan push edilir */
};

/* Interrupt handler fonksiyon tipi */
typedef void (*interrupt_handler_t)(struct registers*);

/* Handler kayit fonksiyonu */
void register_interrupt_handler(uint8_t n, interrupt_handler_t handler);

/* C tarafindaki handler'lar (Assembly stub'lardan cagirilir) */
void isr_handler(struct registers* regs);
void irq_handler(struct registers* regs);

#endif /* ISR_H */

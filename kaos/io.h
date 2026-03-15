#ifndef IO_H
#define IO_H

#include "types.h"

/* Porta 1 byte veri gonder */
static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

/* Porttan 1 byte veri oku */
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

/* Kisa bir bekleme (I/O port'a dummy yazma) */
static inline void io_wait(void) {
    outb(0x80, 0);
}

#endif /* IO_H */

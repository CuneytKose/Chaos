#include "keyboard.h"
#include "isr.h"
#include "io.h"
#include "vga.h"

/* ============================================
 * Scancode -> ASCII Donusum Tablosu
 *
 * Klavye her tusa basildiginda bir "scancode" gonderir.
 * Bu tablo scancode'u insanin okuyacagi ASCII karaktere cevirir.
 * Ornegin: scancode 0x1E -> 'a'
 * ============================================ */
static const char scancode_to_ascii[] = {
    0,    0,   '1', '2', '3', '4', '5', '6',  /* 0x00-0x07 */
    '7', '8', '9', '0', '-', '=',  0,    0,   /* 0x08-0x0F (0x0E=Backspace, 0x0F=Tab) */
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',  /* 0x10-0x17 */
    'o', 'p', '[', ']',  '\n', 0,  'a', 's',  /* 0x18-0x1F (0x1C=Enter, 0x1D=LCtrl) */
    'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',  /* 0x20-0x27 */
    '\'','`',  0,  '\\','z', 'x', 'c', 'v',  /* 0x28-0x2F (0x2A=LShift) */
    'b', 'n', 'm', ',', '.', '/',  0,   '*',  /* 0x30-0x37 */
    0,   ' ',  0,    0,   0,   0,   0,   0,   /* 0x38-0x3F (0x38=LAlt, 0x39=Space) */
};

/* Klavye kesme handler'i (IRQ 1 -> INT 33) */
static void keyboard_callback(struct registers* regs) {
    (void)regs; /* Kullanilmiyor, uyari bastir */

    /* Port 0x60'tan scancode oku */
    uint8_t scancode = inb(KEYBOARD_DATA_PORT);

    /* Sadece "tusa basma" olaylarini isle (bit 7 = 0) */
    /* Bit 7 = 1 ise "tus birakildi" demek, onu yok say */
    if (scancode & 0x80) {
        return; /* Key release - yoksay */
    }

    /* Backspace ozel durumu */
    if (scancode == 0x0E) {
        vga_putchar('\b');
        return;
    }

    /* Tab ozel durumu */
    if (scancode == 0x0F) {
        vga_putchar('\t');
        return;
    }

    /* Scancode tablosu sinirlarinda mi? */
    if (scancode < sizeof(scancode_to_ascii)) {
        char c = scancode_to_ascii[scancode];
        if (c != 0) {
            vga_putchar(c);
        }
    }
}

/* Klavye kesmesini etkinlestir */
void keyboard_init(void) {
    /* IRQ 1 = INT 33 -> klavye handler'ini kaydet */
    register_interrupt_handler(33, keyboard_callback);
}

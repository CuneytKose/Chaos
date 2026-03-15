#include "vga.h"
#include "io.h"
#include "util.h"

/* ============================================
 * VGA Text Buffer Surucusu
 * Ekran: 80x25 karakter, her karakter 2 byte
 * Bellek adresi: 0xB8000
 * Byte 0: ASCII kodu, Byte 1: Renk bilgisi
 * ============================================ */

static uint16_t* vga_buffer;
static int vga_row;
static int vga_col;
static uint8_t vga_current_color;

/* Ekrani temizle ve cursor'i sifirla */
void vga_init(void) {
    vga_buffer = (uint16_t*)VGA_MEMORY;
    vga_row = 0;
    vga_col = 0;
    vga_current_color = vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_clear();
}

/* Tum ekrani bos karakterle doldur */
void vga_clear(void) {
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            int index = y * VGA_WIDTH + x;
            vga_buffer[index] = vga_entry(' ', vga_current_color);
        }
    }
    vga_row = 0;
    vga_col = 0;
}

/* Ekrani bir satir yukari kaydir (scrolling) */
static void vga_scroll(void) {
    /* Tum satirlari bir yukari tasi */
    for (int y = 0; y < VGA_HEIGHT - 1; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[y * VGA_WIDTH + x] = vga_buffer[(y + 1) * VGA_WIDTH + x];
        }
    }
    /* Son satiri temizle */
    for (int x = 0; x < VGA_WIDTH; x++) {
        vga_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', vga_current_color);
    }
    vga_row = VGA_HEIGHT - 1;
}

/* Donanim cursor'unu guncelle (yanip sonen imlec) */
static void vga_update_cursor(void) {
    uint16_t pos = vga_row * VGA_WIDTH + vga_col;
    outb(0x3D4, 14);           /* Cursor yuksek byte register */
    outb(0x3D5, pos >> 8);
    outb(0x3D4, 15);           /* Cursor dusuk byte register */
    outb(0x3D5, pos & 0xFF);
}

/* Tek karakter yaz */
void vga_putchar(char c) {
    if (c == '\n') {
        /* Yeni satir: sonraki satirin basina git */
        vga_col = 0;
        vga_row++;
    } else if (c == '\t') {
        /* Tab: 4 bosluk */
        vga_col = (vga_col + 4) & ~3;
    } else if (c == '\b') {
        /* Backspace */
        if (vga_col > 0) {
            vga_col--;
            vga_buffer[vga_row * VGA_WIDTH + vga_col] = vga_entry(' ', vga_current_color);
        }
    } else {
        /* Normal karakter yaz */
        int index = vga_row * VGA_WIDTH + vga_col;
        vga_buffer[index] = vga_entry(c, vga_current_color);
        vga_col++;
    }

    /* Satir sonuna geldiyse alt satira gec */
    if (vga_col >= VGA_WIDTH) {
        vga_col = 0;
        vga_row++;
    }

    /* Ekran sonuna geldiyse kaydir */
    if (vga_row >= VGA_HEIGHT) {
        vga_scroll();
    }

    vga_update_cursor();
}

/* String yazdir */
void vga_print(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        vga_putchar(str[i]);
    }
}

/* Renkli string yazdir */
void vga_print_color(const char* str, uint8_t color) {
    uint8_t old_color = vga_current_color;
    vga_current_color = color;
    vga_print(str);
    vga_current_color = old_color;
}

/* Sayi yazdir (int_to_string kullanarak) */
void vga_print_int(int value) {
    char buffer[12]; /* -2147483648 icin yeterli */
    int_to_string(value, buffer);
    vga_print(buffer);
}

/* Mevcut rengi degistir */
void vga_set_color(uint8_t color) {
    vga_current_color = color;
}

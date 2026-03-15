#include "vga.h"
#include "idt.h"
#include "isr.h"
#include "keyboard.h"
#include "util.h"

/* ============================================
 * KaOS - Kernel Ana Fonksiyonu
 *
 * Boot.s'den cagrilir. Sistem baslatma sirasi:
 * 1. VGA ekrani baslatdir
 * 2. IDT (Kesme tablosu) kur
 * 3. Klavye surucusunu baslatdir
 * 4. Kesmeleri etkinlestir (sti)
 * 5. Sonsuz döngu (hlt ile bekleme)
 * ============================================ */
void kernel_main(void) {
    /* 1. VGA ekranini baslat */
    vga_init();

    /* 2. Karsilama mesaji */
    vga_print_color("========================================\n",
                    vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK));
    vga_print_color("  KaOS v0.1 - Isletim Sistemi Cekirdegi\n",
                    vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK));
    vga_print_color("========================================\n\n",
                    vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK));

    /* 3. Sistem bilgileri */
    vga_print("[BILGI] VGA surucusu baslatildi (80x25, 0xB8000)\n");

    /* 4. IDT'yi kur */
    idt_init();
    vga_print("[BILGI] IDT kuruldu (256 giris)\n");
    vga_print("[BILGI] PIC remap edildi (IRQ 0-15 -> INT 32-47)\n");

    /* 5. Klavye surucusunu baslat */
    keyboard_init();
    vga_print("[BILGI] Klavye surucusu baslatildi (IRQ 1)\n\n");

    /* 6. Sayi yazdirma testi */
    vga_print("VGA Buffer adresi: ");
    vga_print_int(0xB8000);
    vga_print("\n");
    vga_print("IDT giris sayisi: ");
    vga_print_int(256);
    vga_print("\n\n");

    /* 7. Kullaniciya bilgi ver */
    vga_print_color("Sistem hazir! Yazmaya baslayabilirsiniz:\n",
                    vga_entry_color(VGA_COLOR_LIGHT_BROWN, VGA_COLOR_BLACK));
    vga_print_color("> ",
                    vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK));

    /* 8. Kesmeleri etkinlestir ve bekle */
    __asm__ volatile ("sti");  /* Set Interrupt Flag */

    /* Sonsuz dongu: islemci kesme gelene kadar bekler */
    while (1) {
        __asm__ volatile ("hlt");  /* Guc tasarrufu */
    }
}

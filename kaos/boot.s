; KaOS Boot Assembly
; Multiboot header + stack kurulumu + kernel_main'e dallanma

; ============================================
; Multiboot Header
; ============================================
section .multiboot
align 4
    dd 0x1BADB002            ; Multiboot magic number
    dd 0x00                  ; Flags (sayfa hizalama yok, bellek bilgisi yok)
    dd -(0x1BADB002 + 0x00)  ; Checksum (magic + flags + checksum = 0)

; ============================================
; Stack Alani (16 KB)
; ============================================
section .bss
align 16
stack_bottom:
    resb 16384               ; 16 KB stack
stack_top:

; ============================================
; Giris Noktasi
; ============================================
section .text
global _start
extern kernel_main

_start:
    ; Stack pointer'i ayarla
    mov esp, stack_top

    ; C kernel'a dallan
    call kernel_main

    ; kernel_main donersa sonsuz donguye gir
    cli                      ; Kesmeleri kapat
.hang:
    hlt                      ; Islemciyi durdur
    jmp .hang                ; Tekrar durdur (guvenlik)

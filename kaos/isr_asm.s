; ============================================
; ISR & IRQ Assembly Stubs
;
; Her kesme icin:
; 1. Hata kodu yoksa dummy push (stack hizalama)
; 2. Kesme numarasini push et
; 3. Registerlari kaydet (pusha)
; 4. C handler'a dallan
; 5. Registerlari geri yukle (popa)
; 6. iret ile geri don
; ============================================

; C handler fonksiyonlari
extern isr_handler
extern irq_handler

; ============================================
; ISR Common Stub
; Tum ISR'lardan ortak olarak cagrilir
; ============================================
isr_common_stub:
    pusha                ; Tum genel amacli registerlari kaydet
    mov ax, ds
    push eax             ; Data segment'i kaydet

    mov ax, 0x10         ; Kernel data segment
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push esp             ; registers struct pointer'i parametre olarak gec
    call isr_handler
    add esp, 4           ; Parametreyi temizle

    pop eax              ; Data segment'i geri yukle
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa                 ; Registerlari geri yukle
    add esp, 8           ; Hata kodu ve kesme numarasini temizle
    iret                 ; Kesmeden don

; ============================================
; IRQ Common Stub
; Tum IRQ'lardan ortak olarak cagrilir
; ============================================
irq_common_stub:
    pusha
    mov ax, ds
    push eax

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push esp
    call irq_handler
    add esp, 4

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa
    add esp, 8
    iret

; ============================================
; ISR Macro - Hata kodu OLMAYAN kesmeler icin
; ============================================
%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    push dword 0        ; Dummy hata kodu (stack hizalama)
    push dword %1       ; Kesme numarasi
    jmp isr_common_stub
%endmacro

; ============================================
; ISR Macro - Hata kodu OLAN kesmeler icin
; ============================================
%macro ISR_ERRCODE 1
global isr%1
isr%1:
    ; CPU zaten hata kodunu push etti
    push dword %1       ; Kesme numarasi
    jmp isr_common_stub
%endmacro

; ============================================
; IRQ Macro
; IRQ numarasini ve karsilik gelen INT numarasini alir
; ============================================
%macro IRQ 2
global irq%1
irq%1:
    push dword 0        ; Dummy hata kodu
    push dword %2       ; INT numarasi (32+IRQ)
    jmp irq_common_stub
%endmacro

; ============================================
; CPU Exceptions (ISR 0-31)
; ============================================
ISR_NOERRCODE 0    ; Division By Zero
ISR_NOERRCODE 1    ; Debug
ISR_NOERRCODE 2    ; Non Maskable Interrupt
ISR_NOERRCODE 3    ; Breakpoint
ISR_NOERRCODE 4    ; Into Detected Overflow
ISR_NOERRCODE 5    ; Out of Bounds
ISR_NOERRCODE 6    ; Invalid Opcode
ISR_NOERRCODE 7    ; No Coprocessor
ISR_ERRCODE   8    ; Double Fault
ISR_NOERRCODE 9    ; Coprocessor Segment Overrun
ISR_ERRCODE   10   ; Bad TSS
ISR_ERRCODE   11   ; Segment Not Present
ISR_ERRCODE   12   ; Stack Fault
ISR_ERRCODE   13   ; General Protection Fault
ISR_ERRCODE   14   ; Page Fault
ISR_NOERRCODE 15   ; Reserved
ISR_NOERRCODE 16   ; Coprocessor Fault
ISR_ERRCODE   17   ; Alignment Check
ISR_NOERRCODE 18   ; Machine Check
ISR_NOERRCODE 19   ; Reserved
ISR_NOERRCODE 20
ISR_NOERRCODE 21
ISR_NOERRCODE 22
ISR_NOERRCODE 23
ISR_NOERRCODE 24
ISR_NOERRCODE 25
ISR_NOERRCODE 26
ISR_NOERRCODE 27
ISR_NOERRCODE 28
ISR_NOERRCODE 29
ISR_NOERRCODE 30
ISR_NOERRCODE 31

; ============================================
; Hardware IRQs (IRQ 0-15 -> INT 32-47)
; ============================================
IRQ 0,  32   ; Programmable Interval Timer
IRQ 1,  33   ; Klavye
IRQ 2,  34   ; Cascade (Slave PIC)
IRQ 3,  35   ; COM2
IRQ 4,  36   ; COM1
IRQ 5,  37   ; LPT2
IRQ 6,  38   ; Floppy Disk
IRQ 7,  39   ; LPT1 / Spurious
IRQ 8,  40   ; CMOS Real-Time Clock
IRQ 9,  41   ; Free / ACPI
IRQ 10, 42   ; Free
IRQ 11, 43   ; Free
IRQ 12, 44   ; PS/2 Mouse
IRQ 13, 45   ; FPU / Coprocessor
IRQ 14, 46   ; Primary ATA Hard Disk
IRQ 15, 47   ; Secondary ATA Hard Disk

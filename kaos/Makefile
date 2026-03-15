# ============================================
# KaOS Makefile
# i686-elf-gcc cross-compiler (M4 MacBook Air)
# ============================================

# Cross-compiler araclari
CC = i686-elf-gcc
LD = i686-elf-ld
AS = nasm

# Derleyici flag'leri
# -ffreestanding: standart kutuphane yok
# -nostdlib: sistem kutuphanelerini linkleme
# -fno-builtin: derleyici dahili fonksiyonlarini kullanma
# -fno-stack-protector: stack korumasi yok
CFLAGS = -ffreestanding -nostdlib -fno-builtin -fno-stack-protector \
         -Wall -Wextra -c

# NASM flag'leri (ELF 32-bit cikti)
ASFLAGS = -f elf32

# Linker flag'leri
LDFLAGS = -T linker.ld -nostdlib

# Cikti dosyasi
KERNEL = kaos.bin

# Kaynak dosyalari
C_SOURCES = kernel.c vga.c util.c idt.c isr.c keyboard.c
ASM_SOURCES = boot.s isr_asm.s

# Object dosyalari
C_OBJECTS = $(C_SOURCES:.c=.o)
ASM_OBJECTS = $(ASM_SOURCES:.s=.o)
OBJECTS = $(ASM_OBJECTS) $(C_OBJECTS)

# ============================================
# Hedefler
# ============================================

all: $(KERNEL)

$(KERNEL): $(OBJECTS)
	$(LD) $(LDFLAGS) -o $@ $^
	@echo ""
	@echo "========================================="
	@echo "  KaOS basariyla derlendi: $(KERNEL)"
	@echo "  Boyut: $$(wc -c < $(KERNEL)) byte"
	@echo "========================================="

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $<

%.o: %.s
	$(AS) $(ASFLAGS) -o $@ $<

# QEMU ile calistir
run: $(KERNEL)
	qemu-system-i386 -kernel $(KERNEL)

# QEMU debug modu (GDB icin)
debug: $(KERNEL)
	qemu-system-i386 -kernel $(KERNEL) -s -S

clean:
	rm -f $(OBJECTS) $(KERNEL)

.PHONY: all run debug clean

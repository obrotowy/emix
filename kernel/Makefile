ARCH?=x86
AS=nasm
PP=cpp
CC=i686-elf-gcc

ASFLAGS?=-Iinclude
PPFLAGS?=-P -Iinclude -DASM_FILE
CFLAGS=-Iinclude -O2 -g -ffreestanding -c -Wall
ARCHDIR=arch/$(ARCH)

include $(ARCHDIR)/make.config

ASFLAGS:=$(ASFLAGS) $(KERNEL_ARCH_ASFLAGS)
LDFLAGS:=$(LDFLAGS) $(KERNEL_ARCH_LDFLAGS)
PPFLAGS:=$(PPFLAGS) $(KERNEL_ARCH_PPFLAGS)
CFLAGS:=$(CFLAGS) $(KERNEL_ARCH_CFLAGS)

KERNEL_OBJS=\
	$(KERNEL_ARCH_OBJS) \
	syscall.o \
	syscalls/write.o \
	process.o \
	console.o

.SUFFIXES: .o .c .i .asm

all: kernel.elf

kernel.elf: $(KERNEL_OBJS)
	ld -T $(ARCHDIR)/linker.ld $(KERNEL_OBJS) -o $@ $(LDFLAGS)
	grub2-file --is-x86-multiboot2 $@

.i.o:
	$(AS) $(ASFLAGS) $< -o $@

.asm.i:
	$(PP) $(PPFLAGS) $< -o $@

.c.o:
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f kernel.elf
	rm -f $(KERNEL_OBJS) *.o */*.o */*/*.o
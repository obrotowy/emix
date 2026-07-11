ARCH?=x86
AS=nasm
PP=cpp

ASFLAGS?=-Iinclude
PPFLAGS?=-P -Iinclude -DASM_FILE
ARCHDIR=arch/$(ARCH)

include $(ARCHDIR)/make.config

ASFLAGS:=$(ASFLAGS) $(KERNEL_ARCH_ASFLAGS)
LDFLAGS:=$(LDFLAGS) $(KERNEL_ARCH_LDFLAGS)
PPFLAGS:=$(PPFLAGS) $(KERNEL_ARCH_PPFLAGS)

KERNEL_OBJS=\
	$(KERNEL_ARCH_OBJS)

.SUFFIXES: .o .c .i .asm

all: kernel.elf

kernel.elf: $(KERNEL_OBJS)
	ld -T $(ARCHDIR)/linker.ld $< -o $@ $(LDFLAGS)
	grub2-file --is-x86-multiboot2 $@

.i.o:
	$(AS) $(ASFLAGS) $< -o $@

.asm.i:
	$(PP) $(PPFLAGS) $< -o $@

clean:
	rm -f kernel.elf
	rm -f $(BOJS) *.o */*.o */*/*.o
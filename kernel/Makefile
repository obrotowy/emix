ARCH?=i686
AS=nasm

ASFLAGS?=-Iinclude

ARCHDIR=arch/$(ARCH)

include $(ARCHDIR)/make.config

ASFLAGS:=$(ASFLAGS) $(KERNEL_ARCH_ASFLAGS)
LDFLAGS:=$(LDFLAGS) $(KERNEL_ARCH_LDFLAGS)

KERNEL_OBJS=\
	$(KERNEL_ARCH_OBJS)

.SUFFIXES: .o .c .asm

all: kernel.elf

kernel.elf: $(KERNEL_OBJS)
	ld -T $(ARCHDIR)/linker.ld $< -o $@ $(LDFLAGS)
	grub2-file --is-x86-multiboot2 $@

.asm.o:
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -f kernel.elf
	rm -f $(BOJS) *.o */*.o */*/*.o
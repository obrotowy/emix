QEMU?=qemu-system-i386
MKRESCUE?=grub2-mkrescue
OUTDIR?=rootfs

qemu: iso
	$(QEMU) emix.img

all: iso

iso: $(OUTDIR)/boot/kernel.elf
	$(MKRESCUE) $(OUTDIR) -o emix.img

$(OUTDIR)/boot/kernel.elf: kernel/kernel.elf
	mkdir -p $(OUTDIR)/boot
	cp $< $@

kernel/kernel.elf:
	make -C kernel/

clean:
	make -C kernel clean
	rm -f $(OUTDIR)/boot/kernel.elf
	rm -f emix.img

CC = /c/FreezeOS/tools/bin/i686-elf-gcc.exe
NASM = nasm
GRUB_FILE = /c/FreezeOS/tools/grub/grub-file.exe
XORRISO = xorriso
QEMU = qemu-system-i386

BUILD = build
SRC = src
ISO = iso

CFLAGS = -std=gnu11 -ffreestanding -fno-pie \
		 -Iinclude \
         -fno-stack-protector -fno-builtin \
         -m32 -O2 -Wall -Wextra

LDFLAGS = -T $(SRC)/linker.ld -ffreestanding -fno-pie \
          -nostdlib -m32 -Wl,--build-id=none \
          -Wl,-Map=$(BUILD)/freezeos.map

.PHONY: all clean check iso run

all: $(BUILD)/freezeos.elf

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: $(SRC)/boot.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/kernel.o: $(SRC)/kernel.c | $(BUILD)
	$(CC) -c $< -o $@ $(CFLAGS)
	
$(BUILD)/vga.o: $(SRC)/drivers/vga.c | $(BUILD)
	$(CC) -c $< -o $@ $(CFLAGS)

$(BUILD)/freezeos.elf: $(BUILD)/boot.o $(BUILD)/kernel.o $(BUILD)/vga.o $(SRC)/linker.ld
	$(CC) $(LDFLAGS) -o $@ \
		$(BUILD)/boot.o \
		$(BUILD)/kernel.o \
		$(BUILD)/vga.o \
		-lgcc

check: $(BUILD)/freezeos.elf
	$(GRUB_FILE) --is-x86-multiboot $<
	@echo FreezeOS kernel: Multiboot OK

iso: check
	cp $(BUILD)/freezeos.elf $(ISO)/boot/freezeos.elf
	$(XORRISO) -as mkisofs \
		-R \
		-b boot/grub/eltorito.img \
		-no-emul-boot \
		-boot-load-size 4 \
		-boot-info-table \
		-o $(BUILD)/freezeos.iso \
		$(ISO)

run: iso
	$(QEMU) -accel tcg -m 256M \
		-cdrom $(BUILD)/freezeos.iso -boot d

clean:
	rm -f $(BUILD)/boot.o
	rm -f $(BUILD)/kernel.o
	rm -f $(BUILD)/freezeos.elf
	rm -f $(BUILD)/freezeos.map
	rm -f $(BUILD)/freezeos.iso

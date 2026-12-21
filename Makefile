
CC = /c/FreezeOS/tools/bin/i686-elf-gcc.exe
NASM = nasm
GRUB_FILE = /c/FreezeOS/tools/grub/grub-file.exe
XORRISO = xorriso
QEMU = qemu-system-i386

BUILD = build
SRC = src
ISO = iso

C_SOURCES = $(shell find $(SRC) -type f -name '*.c')
C_OBJECTS = $(patsubst $(SRC)/%.c,$(BUILD)/%.o,$(C_SOURCES))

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

$(BUILD)/%.o: $(SRC)/%.c
	mkdir -p $(@D)
	$(CC) -c $< -o $@ $(CFLAGS)

$(BUILD)/freezeos.elf: $(BUILD)/boot.o $(C_OBJECTS) $(SRC)/linker.ld
	$(CC) $(LDFLAGS) -o $@ \
		$(BUILD)/boot.o \
		$(C_OBJECTS) \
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

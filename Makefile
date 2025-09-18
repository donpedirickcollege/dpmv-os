CC=gcc
AS=nasm
LD=ld
OBJCOPY=objcopy
QEMU=qemu-system-x86_64

CFLAGS=-m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
       -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS=-melf_i386 -Ttext 0x1000 --oformat binary
ASFLAGS=-felf32

OS_NAME=don-pedrick-college-os
VERSION=0.1-test
ISO_NAME=$(OS_NAME)-$(VERSION).iso

KERNEL_DIR=kernel
BUILD_DIR=build
ISO_DIR=iso
BOOT_DIR=boot

KERNEL_SOURCES=$(shell find $(KERNEL_DIR) -name "*.c")
KERNEL_ASM_SOURCES=$(shell find $(KERNEL_DIR) -name "*.S")
KERNEL_OBJECTS=$(KERNEL_SOURCES:.c=.o) $(KERNEL_ASM_SOURCES:.S=.o)

.PHONY: all clean kernel iso run install

all: kernel iso

kernel: $(BUILD_DIR)/kernel.bin

$(BUILD_DIR)/kernel.bin: $(KERNEL_OBJECTS)
	mkdir -p $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $<

%.o: %.S
	$(AS) $(ASFLAGS) -o $@ $<

iso: $(BUILD_DIR)/$(ISO_NAME)

$(BUILD_DIR)/$(ISO_NAME): kernel
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(BUILD_DIR)/kernel.bin $(ISO_DIR)/boot/vmlinuz-dpmv
	cp $(BOOT_DIR)/grub/grub.cfg $(ISO_DIR)/boot/grub/
	
	echo "#!/bin/sh" > $(ISO_DIR)/boot/grub/grub-mkrescue.sh
	echo 'exec grub-mkrescue -o $(BUILD_DIR)/$(ISO_NAME) $(ISO_DIR)' >> $(ISO_DIR)/boot/grub/grub-mkrescue.sh
	chmod +x $(ISO_DIR)/boot/grub/grub-mkrescue.sh
	$(ISO_DIR)/boot/grub/grub-mkrescue.sh

run: iso
	$(QEMU) -cdrom $(BUILD_DIR)/$(ISO_NAME) -m 1G -enable-kvm -cpu host -smp 4

run-safe: iso
	$(QEMU) -cdrom $(BUILD_DIR)/$(ISO_NAME) -m 1G -cpu qemu64 -smp 2

debug: iso
	$(QEMU) -cdrom $(BUILD_DIR)/$(ISO_NAME) -m 1G -s -S -enable-kvm

install: iso
	@echo "Don Pedrick College OS Installation"
	@echo "=================================="
	@echo "Domain: donpedrickcollege.tech"
	@echo "Developer: Dineth Nethsara"
	@echo "Support: +94741566800"
	@echo ""
	@echo "To install on real hardware:"
	@echo "1. Write ISO to USB: dd if=$(BUILD_DIR)/$(ISO_NAME) of=/dev/sdX bs=4M"
	@echo "2. Boot from USB and follow installation wizard"
	@echo "3. Enjoy the most advanced OS ever created!"

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(ISO_DIR)
	find . -name "*.o" -delete

dist: clean iso
	mkdir -p dist
	cp $(BUILD_DIR)/$(ISO_NAME) dist/
	tar czf dist/$(OS_NAME)-$(VERSION)-source.tar.gz --exclude=dist --exclude=.git .

test: iso
	$(QEMU) -cdrom $(BUILD_DIR)/$(ISO_NAME) -m 512M -display none -serial stdio -monitor none

benchmark: iso
	$(QEMU) -cdrom $(BUILD_DIR)/$(ISO_NAME) -m 2G -enable-kvm -cpu host -smp 8 -display none

help:
	@echo "Don Pedrick College OS Build System"
	@echo "=================================="
	@echo "Available targets:"
	@echo "  all      - Build kernel and create ISO"
	@echo "  kernel   - Build kernel binary only"
	@echo "  iso      - Create bootable ISO image"
	@echo "  run      - Run OS in QEMU with KVM"
	@echo "  run-safe - Run OS in QEMU without KVM"
	@echo "  debug    - Run OS with GDB debugging"
	@echo "  install  - Show installation instructions"
	@echo "  clean    - Remove build files"
	@echo "  dist     - Create distribution packages"
	@echo "  test     - Run automated tests"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Don Pedrick College OS $(VERSION)"
	@echo "Developed by: Dineth Nethsara"
	@echo "Support: +94741566800"
	@echo "Website: donpedrickcollege.tech"
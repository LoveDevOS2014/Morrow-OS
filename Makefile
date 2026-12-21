SHELL := /bin/sh

CLANG ?= clang
LD ?= ld
PYTHON ?= python3
LIMINE_VERSION := v8.7.0-binary
LIMINE_DIR := .deps/limine-$(LIMINE_VERSION)
BUILD_DIR := build
ISO_ROOT := $(BUILD_DIR)/iso-root
KERNEL := $(BUILD_DIR)/morrow.elf
ISO := $(BUILD_DIR)/morrowos-0.1-x86_64.iso

CPPFLAGS := -Iinclude
CFLAGS := --target=x86_64-unknown-none-elf -std=c11 -O2 -g \
	-ffreestanding -fno-builtin -fno-stack-protector -fno-pic -fno-pie \
	-fno-asynchronous-unwind-tables -fno-unwind-tables -mno-red-zone \
	-mno-mmx -mno-sse -mno-sse2 -mcmodel=kernel \
	-Wall -Wextra -Wpedantic
ASFLAGS := --target=x86_64-unknown-none-elf -g
LDFLAGS := -m elf_x86_64 -nostdlib -static --build-id=none \
	-z max-page-size=0x1000 -T linker.ld

C_SOURCES := \
	kernel/main.c \
	kernel/console.c \
	kernel/cpu.c \
	kernel/panic.c \
	kernel/memory/memory.c \
	kernel/memory/range.c \
	kernel/shell/parser.c \
	kernel/shell/shell.c \
	arch/x86_64/serial.c \
	arch/x86_64/interrupts/idt.c \
	arch/x86_64/reboot.c
ASM_SOURCES := arch/x86_64/boot/entry.S
OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES)) \
	$(patsubst %.S,$(BUILD_DIR)/%.o,$(ASM_SOURCES))

.PHONY: all kernel iso limine test check run info clean

all: kernel

kernel: $(KERNEL)

$(KERNEL): $(OBJECTS) linker.ld
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CLANG) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.S
	@mkdir -p $(@D)
	$(CLANG) $(ASFLAGS) -c $< -o $@

limine:
	@if [ -d "$(LIMINE_DIR)/.git" ]; then \
		echo "Limine $(LIMINE_VERSION) already present at $(LIMINE_DIR)"; \
	else \
		mkdir -p .deps; \
		git clone --depth=1 --single-branch --branch="$(LIMINE_VERSION)" \
			https://github.com/limine-bootloader/limine.git "$(LIMINE_DIR)"; \
	fi
	@if [ ! -x "$(LIMINE_DIR)/limine" ]; then \
		$(MAKE) -C "$(LIMINE_DIR)"; \
	fi

$(LIMINE_DIR)/limine: | limine
	@test -x "$@" || { echo "Limine host utility was not built." >&2; exit 1; }

iso: $(ISO)

$(ISO): $(KERNEL) boot/limine/limine.conf $(LIMINE_DIR)/limine
	rm -rf $(ISO_ROOT)
	mkdir -p $(ISO_ROOT)/boot $(ISO_ROOT)/EFI/BOOT
	cp $(KERNEL) $(ISO_ROOT)/boot/morrow.elf
	cp boot/limine/limine.conf $(ISO_ROOT)/limine.conf
	cp $(LIMINE_DIR)/limine-bios.sys $(ISO_ROOT)/boot/limine-bios.sys
	cp $(LIMINE_DIR)/limine-bios-cd.bin $(ISO_ROOT)/boot/limine-bios-cd.bin
	cp $(LIMINE_DIR)/limine-uefi-cd.bin $(ISO_ROOT)/boot/limine-uefi-cd.bin
	cp $(LIMINE_DIR)/BOOTX64.EFI $(ISO_ROOT)/EFI/BOOT/BOOTX64.EFI
	xorriso -as mkisofs -R -r -J -b boot/limine-bios-cd.bin \
		-no-emul-boot -boot-load-size 4 -boot-info-table \
		--efi-boot boot/limine-uefi-cd.bin --efi-boot-part \
		--efi-boot-image --protective-msdos-label \
		$(ISO_ROOT) -o $@
	$(LIMINE_DIR)/limine bios-install $@

test: $(BUILD_DIR)/tests/test_core
	$(BUILD_DIR)/tests/test_core

$(BUILD_DIR)/tests/test_core: tests/test_core.c kernel/shell/parser.c \
	kernel/memory/range.c kernel/memory/memory.c
	@mkdir -p $(@D)
	$(CLANG) -std=c11 -Wall -Wextra -Wpedantic -Iinclude \
		tests/test_core.c kernel/shell/parser.c kernel/memory/range.c \
		kernel/memory/memory.c -o $@

check: iso test
	$(PYTHON) tools/check_build.py $(KERNEL) $(ISO) boot/limine/limine.conf
	$(PYTHON) tools/qemu_smoke.py $(ISO) $(BUILD_DIR)/qemu-serial.log

run: iso
	qemu-system-x86_64 -M q35 -m 256M -cdrom $(ISO) -boot d \
		-display none -serial stdio -monitor none -no-reboot -no-shutdown

info:
	@echo "Project: MorrowOS 0.1 — First Light"
	@echo "Target: x86_64-unknown-none-elf (Clang), GNU ld elf_x86_64"
	@echo "Limine: $(LIMINE_VERSION)"
	@echo "Kernel: $(KERNEL)"
	@echo "ISO: $(ISO)"
	@echo "Host: $$(uname -srm)"
	@echo "Disk: $$(df -h . | tail -n 1)"
	@echo "Compiler: $$($(CLANG) --version | head -n 1)"
	@echo "Required image tools: xorriso, mtools, QEMU"

clean:
	rm -rf $(BUILD_DIR)

# Tools
NASM  := nasm
CXX   := g++
LD    := ld
GRUB  := grub-mkrescue
QEMU  := qemu-system-i386

# Flags
CXXFLAGS  := -m32 -ffreestanding -O2 -Wall -Wextra \
             -fno-exceptions -fno-rtti -fno-pie -fno-pic \
             -std=gnu++17 -MMD -MP
NASMFLAGS := -f elf32
LDFLAGS   := -m elf_i386

# Dirs
BUILD_DIR := build
ISO_DIR   := isodir
BOOT_DIR  := $(ISO_DIR)/boot
GRUB_DIR  := $(BOOT_DIR)/grub

# Sources
CPP_SRCS := $(shell find kernel/src -name '*.cpp')
ASM_SRCS := $(shell find boot kernel/src -name '*.asm')

# Objects
CPP_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CPP_SRCS))
ASM_OBJS := $(patsubst %.asm,$(BUILD_DIR)/%.asm.o,$(ASM_SRCS))
OBJS     := $(CPP_OBJS) $(ASM_OBJS)

DEPS     := $(CPP_OBJS:.o=.d)

# Outputs
LDSCRIPT   := kernel/linker.ld
KERNEL_ELF := kernel.elf
ISO_IMG    := RanaOS.iso

# -----------------------------------------------------------------------------
.PHONY: all iso run clean

all: iso

# Compile C++
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -Ikernel/include -c $< -o $@

# Compile ASM
$(BUILD_DIR)/%.asm.o: %.asm
	@mkdir -p $(dir $@)
	$(NASM) $(NASMFLAGS) $< -o $@

# Link
$(KERNEL_ELF): $(OBJS) $(LDSCRIPT)
	$(LD) $(LDFLAGS) -T $(LDSCRIPT) -o $@ $(OBJS)

# Build ISO
iso: $(KERNEL_ELF)
	@mkdir -p $(GRUB_DIR)
	@cp $(KERNEL_ELF) $(BOOT_DIR)/kernel.elf
	@cp grub/grub.cfg $(GRUB_DIR)/grub.cfg
	@cp program.meow $(BOOT_DIR)/program.meow
	@$(GRUB) -o $(ISO_IMG) $(ISO_DIR) --modules="multiboot part_msdos"
	@echo ">>> ISO built: $(ISO_IMG)"

# Run in QEMU
run: iso
	$(QEMU) -cdrom $(ISO_IMG) -m 512M -curses

# Clean
clean:
	@rm -rf $(BUILD_DIR) $(KERNEL_ELF) $(ISO_IMG) $(ISO_DIR)
	@echo ">>> Clean"

-include $(DEPS)


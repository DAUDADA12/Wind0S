CC  = gcc
CXX = g++
NASM = nasm
LD = ld
OBJCOPY = objcopy

ARCH = -m32
CFLAGS = $(ARCH) -ffreestanding -O2 -Wall -Wextra -Ikernel -c
CXXFLAGS = $(ARCH) -ffreestanding -O2 -Wall -Wextra -fno-exceptions -fno-rtti -std=c++17 -Ikernel -c
LDFLAGS = -m elf_i386 -T kernel/linker.ld -nostdlib

LIBGCC = $(shell $(CC) $(ARCH) -print-libgcc-file-name)

FS_IMAGE   = windos.fs.img
FS_SECTORS = 64

KERNEL_OBJS = \
  kernel/entry.o \
  kernel/kernel.o \
  kernel/string.o \
  kernel/vga.o \
  kernel/keyboard.o \
  kernel/terminal.o \
  kernel/command.o \
  kernel/serial.o \
  kernel/ata.o \
  kernel/fs.o

CMD_SRCS_C   := $(shell find commands -type f -name '*.c')
CMD_SRCS_CPP := $(shell find commands -type f -name '*.cpp')
CMD_OBJS := $(patsubst commands/%.c,commands/%.o,$(CMD_SRCS_C)) \
            $(patsubst commands/%.cpp,commands/%.o,$(CMD_SRCS_CPP))

all: windos.img $(FS_IMAGE)

boot/bootloader.bin: boot/bootloader.asm kernel.bin
	$(NASM) -f bin -DKERNEL_SECTORS=$$(( ($$(stat -c %s kernel.bin) + 511) / 512 )) $< -o $@

kernel/%.o: kernel/%.asm
	$(NASM) -f elf32 $< -o $@

kernel/%.o: kernel/%.c
	$(CC) $(CFLAGS) $< -o $@

kernel/%.o: kernel/%.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

commands/%.o: commands/%.c
	$(eval _ns := $(patsubst commands/%/,%,$(dir $<)))
	$(eval _ns := $(if $(filter-out commands/,$(dir $<)),$(_ns),))
	$(CC) $(CFLAGS) $(if $(_ns),-DCMD_NAMESPACE=\"$(_ns)\",) $< -o $@

commands/%.o: commands/%.cpp
	$(eval _ns := $(patsubst commands/%/,%,$(dir $<)))
	$(eval _ns := $(if $(filter-out commands/,$(dir $<)),$(_ns),))
	$(CXX) $(CXXFLAGS) $(if $(_ns),-DCMD_NAMESPACE=\"$(_ns)\",) $< -o $@

kernel.bin: $(KERNEL_OBJS) $(CMD_OBJS)
	$(LD) $(LDFLAGS) -o kernel.elf $(KERNEL_OBJS) $(CMD_OBJS) $(LIBGCC)
	$(OBJCOPY) -O binary kernel.elf kernel.bin

windos.img: boot/bootloader.bin kernel.bin
	dd if=/dev/zero of=windos.img bs=512 count=2880 status=none
	dd if=boot/bootloader.bin of=windos.img conv=notrunc status=none
	dd if=kernel.bin of=windos.img bs=512 seek=1 conv=notrunc status=none

$(FS_IMAGE):
	dd if=/dev/zero of=$@ bs=512 count=$(FS_SECTORS) status=none

run: windos.img $(FS_IMAGE)
	qemu-system-i386 -fda windos.img -drive file=$(FS_IMAGE),format=raw,if=ide,index=0

clean:
	rm -f boot/bootloader.bin kernel/*.o kernel.elf kernel.bin windos.img $(FS_IMAGE)
	find commands -name '*.o' -delete

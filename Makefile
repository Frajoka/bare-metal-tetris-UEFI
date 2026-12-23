INCLUDES= -I/usr/include/efi -I/usr/include/efi/x86_64
SRCS = $(wildcard ./src/*.c)
TARGET = tetris/EFI/BOOT/BOOTX64.EFI

all:
	x86_64-w64-mingw32-gcc -ffreestanding -fno-stack-protector -fno-stack-check -fshort-wchar -mno-red-zone $(INCLUDES) -DGNU_EFI_USE_MS_ABI -nostdlib -Wl,--dll -Wl,--subsystem,10 -e efi_main $(SRCS) -o $(TARGET)
	qemu-system-x86_64 -bios /usr/share/ovmf/OVMF.fd -drive format=raw,file=fat:rw:tetris

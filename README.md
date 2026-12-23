# Bare-Metal Tetris for UEFI

> 🚧 **Work in Progress** — This project is in an early planning and development stage. Features described below are planned and may change.

## 🎮 Overview

Bare-Metal Tetris for UEFI is an educational project exploring how to build a classic game that boots and runs directly in a 64-bit UEFI environment, without an operating system. The planned implementation uses pure C and direct calls through `EFI_SYSTEM_TABLE`, without external UEFI libraries such as GNU-EFI or `efilib.h`. Graphics will use the UEFI Graphics Output Protocol (GOP) at the display's native resolution. Development builds are tested in QEMU with OVMF firmware.

## ✨ Key Features (Planned)

- Compact game board storing each cell in 3 bits.
- Event-driven main loop using UEFI `WaitForEvent`.
- Double buffering with a Secondary Frame Buffer and nearest-neighbor scaling.
- Modern, responsive game controls.

## 🛣️ Development Roadmap

### 1. Core Game Logic

- [ ] Build a minimal playable game loop and state model.
- [ ] Implement a compact 10×30 board with 3-bit cells.
- [ ] Represent tetrominoes with 4×4 bitmasks.
- [ ] Add piece movement, collision detection, locking, and line clearing.

### 2. Gameplay Mechanics

- [ ] Add simplified SRS rotation with horizontal wall kicks and no floor kicks.
- [ ] Implement a 7-bag piece generator.
- [ ] Add scoring and increasing speed curves.

### 3. Graphics and UEFI Integration

- [ ] Render at the native resolution through GOP.
- [ ] Add a Secondary Frame Buffer and nearest-neighbor scaling.
- [ ] Embed the game's sprites and font.
- [ ] Implement an event-driven `WaitForEvent` loop.
- [ ] Add a classic Tetris-style HUD.

### 4. Future Ideas (Post-MVP)

- [ ] Explore audio through the PC Speaker or MIDI.
- [ ] Save high scores in UEFI NVRAM.

## 🧰 Build and Run

### Linux prerequisites

- GNU Make.
- The `x86_64-w64-mingw32-gcc` cross-compiler.
- EFI headers available at `/usr/include/efi` and `/usr/include/efi/x86_64`.
- QEMU's `qemu-system-x86_64`.
- OVMF firmware at `/usr/share/ovmf/OVMF.fd`.

On Debian or Ubuntu, the corresponding packages can be installed with:

```sh
sudo apt install build-essential gcc-mingw-w64-x86-64 gnu-efi qemu-system-x86 ovmf
```

### Build and launch

The default Makefile target compiles the EFI application and then launches it in QEMU with OVMF. Run:

```sh
make
```

For reference, the Makefile runs these commands in sequence:

```sh
x86_64-w64-mingw32-gcc -ffreestanding -fno-stack-protector -fno-stack-check -fshort-wchar -mno-red-zone -I/usr/include/efi -I/usr/include/efi/x86_64 -DGNU_EFI_USE_MS_ABI -nostdlib -Wl,--dll -Wl,--subsystem,10 -e efi_main *.c -o tetris/EFI/BOOT/BOOTX64.EFI
qemu-system-x86_64 -bios /usr/share/ovmf/OVMF.fd -drive format=raw,file=fat:rw:tetris
```

## ⚠️ Disclaimer

This is a non-commercial educational project and is not affiliated with The Tetris Company.

## 📚 References

* [2009 Tetris Design Guideline](https://dn720004.ca.archive.org/0/items/2009-tetris-variant-concepts_202201/2009%20Tetris%20Design%20Guideline.pdf) (The Tetris Company) — Official specification used as a reference for core mechanics, board dimensions, Super Rotation System (SRS), 7-bag randomization, and scoring rules.
* [Tetris Guideline — TetrisWiki](https://tetris.wiki/Tetris_Guideline) — Community documentation detailing standardized playfield rules, tetromino spawn orientations, lock delay, and modern gameplay conventions.

---

This README was created with AI assistance from an AI assistant using Copilot SDK in VS Code.

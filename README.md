# Bare-Metal Tetris for UEFI

**🚧 Status:** Work in progress  
**💻 Platform:** x86_64 UEFI  
**🔤 Language:** C

A native, bare-metal Tetris project built to run without an operating system. It uses UEFI services for graphics and input and aims to implement the game around a configurable two-dimensional cellular-automaton board.

## 🎯 Project Vision

The project treats the Tetris board as a grid of independent cells rather than as a collection of hard-coded sprite states. Each cell should store a compact state that determines whether it is empty and, if occupied, which color or type it represents.

The intended long-term representation is a packed bitmap or palette-based board, such as:

- 3 bits per cell for up to eight palette entries
- Packed storage across bytes instead of one byte per cell
- A separate palette mapping compact cell values to rendering colors
- Configurable board width and height
- No fixed relationship between board dimensions and game logic

Using palette indexes can keep the board memory-efficient and make the renderer independent from the board format. It also leaves room for additional cell states, such as locked, falling, flashing, or otherwise animated cells.

Packed data is deliberately challenging to implement in C. It requires careful bit extraction, masking, shifting, bounds checking, and cache- or structure-friendly access patterns. The final implementation will favor readable and reusable helpers over undocumented bit manipulation.

## ⚛️ Cellular Automaton Engine

The final cellular-automaton model has not been defined yet. The project is exploring a board in which every cell can be evaluated independently, allowing piece movement, locking, row clearing, and special effects to emerge from board state and update rules.

Possible design principles include:

- Board state stored separately from rendering
- Independent or neighborhood-based cell updates
- Compact cell states for color, occupancy, and future behavior
- Clear separation between tetromino simulation and board updates
- Configurable board dimensions and update rules

The current implementation contains an early board update prototype. Its behavior is mainly a foundation for experimenting with the engine and will likely change significantly as the Tetris mechanics and automaton rules are defined.

## 🔧 Current Implementation

- Freestanding x86_64 EFI executable
- UEFI Graphics Output Protocol (GOP) framebuffer access
- Configurable board width and height
- UEFI-provided memory allocation for the board
- Direct pixel rendering of board cells
- Initial board update and row-clearing prototype
- UEFI keyboard input support

## 🗂️ Repository Layout

```text
.
├── main.c                  # UEFI entry point, board, rendering, and input
├── Makefile                # Cross-compilation and QEMU launch
├── README.md
└── tetris/
    ├── EFI/BOOT/BOOTX64.EFI
    └── NvVars
```

## 🧰 Toolchain Requirements

The build is designed for Linux and requires:

- GNU Make
- x86_64 MinGW-w64 GCC
- GNU EFI headers
- QEMU
- OVMF UEFI firmware

Example dependencies on Debian or Ubuntu:

```sh
sudo apt install build-essential gcc-mingw-w64-x86_64 gnu-efi qemu-system-x86 ovmf
```

Package names may vary by distribution.

## 🚀 Build & Launch

Build and run the project in QEMU:

```sh
make
```

The Makefile cross-compiles `main.c` as a freestanding EFI application and writes the result to:

```text
tetris/EFI/BOOT/BOOTX64.EFI
```

It then launches QEMU with OVMF and the `tetris/` directory as a FAT-formatted EFI disk image.

Update the OVMF and QEMU paths in the `Makefile` if they differ on your system.

## 💾 Deployment: Physical Hardware

Copy the contents of `tetris/` to a FAT32-formatted USB drive. The EFI executable must remain at:

```text
EFI/BOOT/BOOTX64.EFI
```

Boot in UEFI mode and select the USB drive from the firmware boot menu.

## 🛣️ Development Roadmap

> [!NOTE]
> This roadmap documents the current technical direction. The final engine, gameplay, and feature order may evolve as the project is developed.

### Foundation

- [x] Freestanding x86_64 UEFI entry point
- [x] Graphics Output Protocol integration
- [x] Configurable `Board` structure
- [x] UEFI board-memory allocation
- [x] Direct framebuffer renderer
- [ ] **Board 2.0:** replace byte-per-cell storage with packed or palette-based data
- [ ] Add safe, reusable board read/write helpers
- [ ] Create a palette and customizable rendering system

### Cellular Engine

- [ ] Define the final cell state model
- [ ] Define the board update and neighborhood rules
- [ ] Separate static cells from active tetromino state
- [ ] Implement deterministic and configurable tick behavior
- [ ] Implement complete row detection and clearing
- [ ] Define and implement specialized cell behaviors

### Tetris Gameplay

- [ ] Generate tetrominoes with configurable randomization
- [ ] Add next-piece and piece-preview systems
- [ ] Implement movement and collision detection
- [ ] Implement rotation and wall kicks
- [ ] Lock active pieces into the board
- [ ] Add line scoring and level progression
- [ ] Detect game-over conditions
- [ ] Add pause, restart, and complete keyboard controls

### Architecture

- [ ] Separate board, engine, renderer, input, and game-state modules
- [ ] Improve the update loop and timing
- [ ] Add configuration for board dimensions and gameplay parameters
- [ ] Add testing tools that do not affect normal gameplay

## 🧠 Architecture Notes

The project currently has no operating-system runtime. Memory allocation, framebuffer access, keyboard input, timing, and program entry are provided directly through UEFI.

Board dimensions and cell data are kept in C structures rather than embedded in the renderer. Future work will continue to separate the board model, automaton update rules, palette, and screen presentation so the implementation can be adapted without rewriting the whole program.

## 📚 References

- [UEFI OSDev Wiki](https://wiki.osdev.org/UEFI)
- [GNU EFI](https://sourceforge.net/projects/gnu-efi/)

---

*This README was created with assistance from GitHub Copilot in VS Code.*

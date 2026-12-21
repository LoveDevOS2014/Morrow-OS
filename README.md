# MorrowOS

**A computer, without the extra noise.**

MorrowOS 0.1 — First Light is an experimental, independent x86_64 hobby
operating system. It has its own small freestanding C kernel, boots through
Limine, and provides a serial-console command environment. It is not a Linux
distribution and does not use another operating system as its kernel.

## What works today

- Limine boot protocol v8, with a BIOS/UEFI hybrid ISO.
- A freestanding x86_64 kernel and linker script.
- COM1 serial output and polled serial input, including ANSI terminal colors.
- CPU vendor/basic CPUID reporting.
- Validated Limine memory-map inspection and a bounded 1 GiB physical-page
  bitmap allocator foundation.
- A loaded IDT with fail-stop gates; hardware interrupts remain disabled.
- Morrow Shell commands: `help`, `about`, `version`, `clear`, `echo`,
  `cpuinfo`, `meminfo`, `uptime`, `reboot`, and `panic-test`.
- Host tests for bounded shell parsing and memory-range arithmetic.

## Honest limitations

This is an experimental bring-up, not a production OS. There is no framebuffer
console, PS/2 keyboard driver, timer, filesystem, disk driver, userspace,
system-call interface, or enabled hardware-interrupt controller. Shell input
comes only from a serial terminal. Uptime is therefore reported unavailable.
The physical allocator tracks pages below 1 GiB and is not yet used to create
page tables or a virtual-memory manager. QEMU testing does not establish
physical-machine compatibility.

## Build and run

Prerequisites: Clang, GNU binutils, GNU Make, Git, Python 3, xorriso, mtools,
and QEMU (`qemu-system-x86_64`). Limine is fetched separately from the official
`limine-bootloader/limine` repository at the pinned `v8.7.0-binary` tag:

```sh
make limine
make
make check
make run
```

`make` builds the kernel ELF. `make iso` creates
`build/morrowos-0.1-x86_64.iso`. `make check` builds the ISO, runs host tests,
inspects the ELF and ISO, and performs a bounded QEMU serial-shell smoke test.
`make run` starts QEMU with a serial terminal; type `help` at `morrow>`. Use
`make clean` to remove generated build outputs
(the downloaded Limine checkout in `.deps/` is kept).

## Project layout

This repository root is the MorrowOS project root; the initial repository
already established it with its README. See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md),
[docs/BUILDING.md](docs/BUILDING.md), and [docs/BOOT_PROCESS.md](docs/BOOT_PROCESS.md).
The practical next milestones are in [docs/ROADMAP.md](docs/ROADMAP.md).

## Build artifacts

Generated artifacts are kept under `build/`, including the debug-symbol kernel
ELF, ISO staging tree, host test binary, and bootable ISO. They are local build
outputs and are intentionally ignored by Git.

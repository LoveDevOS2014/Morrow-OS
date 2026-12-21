# Building MorrowOS

## Required tools

- Clang with `x86_64-unknown-none-elf` support
- GNU `ld`/binutils, GNU Make, Git, and Python 3
- `xorriso` and `mtools` for the Limine hybrid ISO
- `qemu-system-x86_64` for the emulator run

The kernel itself uses Clang's freestanding x86_64 ELF target and GNU `ld`'s
`elf_x86_64` emulation. No host C library or external runtime is linked.
Build artifacts are under `build/`.

On Ubuntu 24.04, the image and emulator tools can be installed with:

```sh
sudo apt-get install --no-install-recommends clang binutils make git python3 xorriso mtools qemu-system-x86
```

Other distributions should use their equivalent package manager. The exact
Limine version is pinned in the Makefile and comes from the official
`limine-bootloader/limine` repository, not an unverified binary download.

## Build

```sh
make limine   # fetches the official v8.7.0-binary source branch into .deps/
make          # compile and link build/morrow.elf
make iso      # stage and create build/morrowos-0.1-x86_64.iso
make test     # host-side parser and memory-range unit tests
make check    # creates ISO, runs tests, inspects ELF/ISO, and boots QEMU briefly
make info     # print target/tool/artifact information
make clean    # remove build/ only; .deps/ is retained
```

`make iso` and `make check` require a prior `make limine`. That target fetches
the pinned official binary-release branch. It does not install system
packages. Compiler and linker diagnostics are left visible; warnings are not
promoted to errors during early bring-up.

## Run

```sh
make run
```

QEMU attaches the guest serial console to the terminal. Use `help` at the
`morrow>` prompt. `panic-test` intentionally halts the VM. `reboot` requests a
reset through the legacy 8042 controller and may be unsupported by some
machines.

The QEMU smoke test is bounded, writes `build/qemu-serial.log`, waits for the
shell prompt, sends `version`, and verifies the returned version string. For
a manual noninteractive boot capture:

```sh
timeout 8s bash -c '(sleep 2; printf "version\n") | qemu-system-x86_64 \
  -M q35 -m 256M -cdrom build/morrowos-0.1-x86_64.iso -boot d \
  -display none -serial stdio -monitor none -no-reboot -no-shutdown'
```

Timeout is expected because the shell keeps running. The serial transcript,
not the timeout exit code, determines whether boot reached the shell.

The verified BIOS QEMU smoke test used QEMU 8.2.2 with 256 MiB of guest RAM.
It reached Morrow Shell and returned the `version` response. The most recent
serial transcript is `build/qemu-serial.log`; this does not verify UEFI boot or
physical hardware.

## Troubleshooting

- If `make iso` reports Limine missing, run `make limine` and retry.
- If tool checks fail, install the corresponding host package. `make info`
  prints the selected compiler target and build paths.
- If serial output is absent in QEMU, verify `-serial stdio` is enabled. The
  kernel intentionally does not write VGA text memory.
- An ISO bootloader launch alone is not proof of kernel boot; check for
  `Morrow Shell ready` and `morrow>` in the serial output.

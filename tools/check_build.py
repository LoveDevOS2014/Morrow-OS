#!/usr/bin/env python3
import pathlib
import subprocess
import sys


def run(*arguments):
    return subprocess.run(arguments, check=True, text=True, capture_output=True).stdout


def main():
    if len(sys.argv) != 4:
        raise SystemExit("usage: check_build.py KERNEL ISO LIMINE_CONFIG")

    kernel, image, config = map(pathlib.Path, sys.argv[1:])
    for path in (kernel, image, config):
        if not path.is_file():
            raise SystemExit(f"required build input is missing: {path}")

    header = run("readelf", "-h", str(kernel))
    for required in ("ELF64", "EXEC", "Advanced Micro Devices X86-64"):
        if required not in header:
            raise SystemExit(f"kernel ELF header does not contain {required!r}")
    sections = run("readelf", "-S", str(kernel))
    if ".limine_requests" not in sections:
        raise SystemExit("Limine request section is missing from kernel ELF")
    undefined = run("nm", "-u", str(kernel)).strip()
    if undefined:
        raise SystemExit(f"kernel contains unresolved symbols:\n{undefined}")

    config_text = config.read_text()
    if "protocol: limine" not in config_text or "boot/morrow.elf" not in config_text:
        raise SystemExit("Limine configuration does not identify the kernel")

    iso_files = run(
        "xorriso", "-indev", str(image), "-find", "/", "-type", "f", "-exec", "echo"
    )
    if "/boot/morrow.elf" not in iso_files or "/limine.conf" not in iso_files:
        raise SystemExit("ISO is missing the kernel or Limine configuration")

    print(f"ELF check: x86_64 executable, Limine requests present, no undefined symbols ({kernel})")
    print(f"ISO check: kernel and Limine config are present ({image})")
    print("Skipped checks: none (host tests run by make check; QEMU boot is a separate test)")


if __name__ == "__main__":
    main()

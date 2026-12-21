#!/usr/bin/env python3
import os
import pathlib
import selectors
import subprocess
import sys
import time


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: qemu_smoke.py ISO SERIAL_LOG")

    image = pathlib.Path(sys.argv[1])
    log_path = pathlib.Path(sys.argv[2])
    if not image.is_file():
        raise SystemExit(f"required ISO is missing: {image}")

    command = [
        "qemu-system-x86_64",
        "-M", "q35",
        "-m", "256M",
        "-cdrom", str(image),
        "-boot", "d",
        "-display", "none",
        "-serial", "stdio",
        "-monitor", "none",
        "-no-reboot",
        "-no-shutdown",
    ]
    process = subprocess.Popen(
        command, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT, bufsize=0
    )
    output = bytearray()
    selector = selectors.DefaultSelector()
    selector.register(process.stdout, selectors.EVENT_READ)
    log_path.parent.mkdir(parents=True, exist_ok=True)

    def wait_for(needle, timeout_seconds):
        deadline = time.monotonic() + timeout_seconds
        while needle not in output:
            remaining = deadline - time.monotonic()
            if remaining <= 0 or process.poll() is not None:
                return False
            for key, _ in selector.select(min(remaining, 0.25)):
                chunk = os.read(key.fd, 4096)
                if not chunk:
                    return False
                output.extend(chunk)
                with log_path.open("ab") as log:
                    log.write(chunk)
        return True

    try:
        log_path.write_bytes(b"")
        if not wait_for(b"morrow> ", 12):
            raise SystemExit("QEMU did not reach the Morrow Shell prompt within 12 seconds")
        process.stdin.write(b"version\r")
        process.stdin.flush()
        if not wait_for(b"Build: 0.1.0 (source release)", 4):
            raise SystemExit("Morrow Shell did not return the expected version response")
        print(f"QEMU BIOS boot: Morrow Shell prompt and version command verified ({log_path})")
    finally:
        selector.close()
        if process.poll() is None:
            process.terminate()
        try:
            process.wait(timeout=2)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()


if __name__ == "__main__":
    main()

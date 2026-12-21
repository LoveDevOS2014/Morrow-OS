# Boot process

1. Firmware starts Limine from the BIOS/UEFI hybrid ISO.
2. Limine reads the root `limine.conf` and loads
   `boot/morrow.elf` using the Limine protocol.
3. The kernel requests Limine base revision 3, an HHDM, and a memory map.
   Limine's base-revision tag is checked before the responses are used.
4. Limine transfers control to `_start` in the higher-half ELF. The entry
   stub disables interrupts, clears the direction flag, aligns the existing
   stack for the x86_64 C ABI, and calls `kernel_main`.
5. The kernel initializes COM1 before printing, validates required response
   pointers, prints optional bootloader and CPUID information, checks memory
   ranges, and initializes its bounded physical-page bitmap.
6. It loads a 256-entry IDT whose gates all fail-stop. Interrupts remain
   disabled; this does not enable a timer or interrupt controller.
7. The kernel starts Morrow Shell. The shell reads polled COM1 input and
   displays `morrow>`.

The kernel currently requests no framebuffer and does not assume VGA text
mode. A missing required protocol response causes a printed panic and halt.
The QEMU serial output is the evidence source for initialization progress.

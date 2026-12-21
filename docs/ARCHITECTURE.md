# MorrowOS architecture

MorrowOS 0.1 is an experimental x86_64 monolithic kernel written in
freestanding C with a small x86_64 assembly entry stub. The repository root is
the project root because the initial repository already contained its project
README there.

## Boot and entry

Limine v8.7.0 loads the ELF using the Limine protocol. The kernel requests
protocol base revision 3, a higher-half direct map, and the memory map. The
assembly entry disables interrupts, clears the direction flag, aligns the
bootloader-provided stack, then calls `kernel_main`. The linker script places
the image in the higher half and retains the Limine request section.

## Console

The only console device implemented is the 16550-compatible COM1 UART. It is
configured for polled serial output and input, with bounded output polling.
ANSI escapes select the amber prompt and clear a compatible serial terminal.
No framebuffer or VGA text memory is accessed. Input is therefore explicitly
serial input, not a PS/2 keyboard.

## Memory

The Limine memory map is validated for required pointers, a bounded entry
count, nonzero lengths, and overflow-safe physical ranges. Only complete,
usable 4 KiB pages below 1 GiB are marked free; all other pages start reserved.
The bitmap allocator returns an HHDM virtual pointer for an allocated physical
page. Its fixed bitmap tracks 1 GiB and it is not used to construct page tables;
this is not a virtual-memory manager.

## Interrupts and time

The kernel installs a packed 256-entry IDT using the current code selector.
Every gate points to a fail-stop handler. The entry stub leaves hardware
interrupts disabled, and no PIC/APIC setup or device IRQ is enabled. There is
no timer source, so uptime is unavailable.

## Shell and drivers

Morrow Shell is a built-in kernel loop. Input acquisition is separate from
length-bounded parsing and command dispatch. Implemented commands are shown
directly by `help`. COM1 and the IDT are the only hardware-specific
subsystems. The 8042 reset request is a best-effort legacy reboot mechanism;
there is no filesystem, block device, persistent storage, user mode, or
system-call boundary.

## Deliberate limits

No feature is claimed beyond the implementation above. Physical hardware
compatibility is unverified; the initial boot target is QEMU. The next
milestones are in [ROADMAP.md](ROADMAP.md).

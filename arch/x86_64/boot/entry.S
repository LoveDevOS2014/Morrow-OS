.section .text.boot, "ax"
.global _start
.type _start, @function
_start:
    cli
    cld
    andq $-16, %rsp
    call kernel_main
1:
    hlt
    jmp 1b
.size _start, . - _start

.section .note.GNU-stack, "", @progbits

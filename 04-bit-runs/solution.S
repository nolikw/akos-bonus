.intel_syntax noprefix
.text
.globl bit_runs
.type bit_runs, @function
bit_runs:
    xor eax, eax

.Lloop:
    mov rcx, rdi
    and rcx, 3
    cmp rcx, 1
    jnz .Lnext
    inc eax

.Lnext:
    shr rdi, 1
    jnz .Lloop
    ret

.size bit_runs, .-bit_runs
.section .note.GNU-stack,"",@progbits

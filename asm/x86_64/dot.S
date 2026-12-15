# //todo: Replace this SSE placeholder with a benchmarked AVX/SSE kernel.

.text

#if defined(__APPLE__)
.globl _ifs_dot_f32
_ifs_dot_f32:
#else
.globl ifs_dot_f32
.type ifs_dot_f32, @function
ifs_dot_f32:
#endif
    xorps %xmm0, %xmm0
    test %rdx, %rdx
    jz 2f
    xorps %xmm1, %xmm1
1:
    movups (%rdi), %xmm2
    movups (%rsi), %xmm3
    mulps %xmm3, %xmm2
    addps %xmm2, %xmm1
    add $16, %rdi
    add $16, %rsi
    sub $4, %rdx
    cmp $4, %rdx
    jae 1b
2:
    movaps %xmm1, %xmm2
    shufps $0x0E, %xmm2, %xmm2
    addps %xmm2, %xmm1
    movaps %xmm1, %xmm2
    shufps $0x01, %xmm2, %xmm2
    addss %xmm2, %xmm1
    movss %xmm1, %xmm0
    ret

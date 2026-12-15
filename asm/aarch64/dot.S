# //todo: Replace this NEON placeholder with a benchmarked AArch64 kernel.

.text

#if defined(__APPLE__)
.globl _ifs_dot_f32
_ifs_dot_f32:
#else
.globl ifs_dot_f32
.type ifs_dot_f32, %function
ifs_dot_f32:
#endif
    movi v0.4s, #0
    cbz x2, 2f
1:
    cmp x2, #4
    b.lt 2f
    ld1 {v1.4s}, [x0], #16
    ld1 {v2.4s}, [x1], #16
    fmla v0.4s, v1.4s, v2.4s
    sub x2, x2, #4
    b 1b
2:
    faddp v0.4s, v0.4s, v0.4s
    faddp s0, v0.2s
    ret

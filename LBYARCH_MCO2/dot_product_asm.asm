; x86-64 MASM Assembly Kernel for Dot Product
; Signature: void dot_product_asm(int n, const double* A, const double* B, double* sdot)
;
; Windows x64 Calling Convention:
;   ECX = n    (integer vector length)
;   RDX = A    (pointer to double-precision vector A)
;   R8  = B    (pointer to double-precision vector B)
;   R9  = sdot (pointer to double-precision result in memory)
;
; Uses scalar SIMD registers (XMM0, XMM1) and scalar SIMD floating-point
; instructions (MOVSD, MULSD, ADDSD).

.code

dot_product_asm PROC
    ; Initialize scalar accumulator xmm0 = 0.0
    xorpd xmm0, xmm0

    ; Guard against n <= 0
    test ecx, ecx
    jle done

    ; Sign-extend n to 64-bit in RCX, initialize index RAX = 0
    movsxd rcx, ecx
    xor rax, rax

loop_start:
    movsd xmm1, qword ptr [rdx + rax * 8]   ; xmm1 = A[i]
    mulsd xmm1, qword ptr [r8 + rax * 8]    ; xmm1 = A[i] * B[i]
    addsd xmm0, xmm1                        ; xmm0 += A[i] * B[i]
    inc rax
    cmp rax, rcx
    jl loop_start

done:
    movsd qword ptr [r9], xmm0              ; *sdot = xmm0
    ret
dot_product_asm ENDP

END

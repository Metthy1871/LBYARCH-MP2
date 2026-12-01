section .text
bits 64
default rel

global dot_product_asm

dot_product_asm:

    XORPS XMM0, XMM0
    XOR R10d, R10d

.loop:

    CMP R10d, R8d
    JGE .done

    MOVSS XMM1, dword [RCX + R10*4]
    MULSS XMM1, dword [RDX + R10*4]
    ADDSS XMM0, XMM1

    INC R10d
    JMP .loop

.done:

    MOVSS dword [R9], XMM0

    ret
.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80076A0C
    .incbin "xg1-us-image.bin", 0x2B60C, 0x4

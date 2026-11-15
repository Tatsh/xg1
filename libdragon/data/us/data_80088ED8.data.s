.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80088ED8
    .incbin "xg1-us-image.bin", 0x3DAD8, 0x8

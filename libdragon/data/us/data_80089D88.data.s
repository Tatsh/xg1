.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80089D88
    .incbin "xg1-us-image.bin", 0x3E988, 0x8

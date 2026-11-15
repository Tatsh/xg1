.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008A4BC
    .incbin "xg1-us-image.bin", 0x3F0BC, 0x4

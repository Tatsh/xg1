.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007F4BC
    .incbin "xg1-us-image.bin", 0x340BC, 0x4

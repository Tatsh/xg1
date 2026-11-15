.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80080258
    .incbin "xg1-us-image.bin", 0x34E58, 0x8

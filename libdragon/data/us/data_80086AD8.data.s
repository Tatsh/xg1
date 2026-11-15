.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80086AD8
    .incbin "xg1-us-image.bin", 0x3B6D8, 0x8

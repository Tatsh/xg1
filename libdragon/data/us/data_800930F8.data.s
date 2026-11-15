.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_800930F8
    .incbin "xg1-us-image.bin", 0x47CF8, 0x8

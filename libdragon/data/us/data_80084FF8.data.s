.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80084FF8
    .incbin "xg1-us-image.bin", 0x39BF8, 0x8

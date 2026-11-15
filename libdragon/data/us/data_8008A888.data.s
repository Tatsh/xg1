.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8008A888
    .incbin "xg1-us-image.bin", 0x3F488, 0x8

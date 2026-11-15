.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8008D0D8
    .incbin "xg1-us-image.bin", 0x41CD8, 0x8

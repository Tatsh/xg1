.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80080008
    .incbin "xg1-us-image.bin", 0x34C08, 0x8

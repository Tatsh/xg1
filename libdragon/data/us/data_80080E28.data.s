.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80080E28
    .incbin "xg1-us-image.bin", 0x35A28, 0x8

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80091A08
    .incbin "xg1-us-image.bin", 0x46608, 0x8

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80090808
    .incbin "xg1-us-image.bin", 0x45408, 0x8

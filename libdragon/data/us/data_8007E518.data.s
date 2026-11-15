.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007E518
    .incbin "xg1-us-image.bin", 0x33118, 0x8

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_800812A8
    .incbin "xg1-us-image.bin", 0x35EA8, 0x8

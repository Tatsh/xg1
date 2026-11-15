.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80088A48
    .incbin "xg1-us-image.bin", 0x3D648, 0x8

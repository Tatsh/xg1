.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80088CFC
    .incbin "xg1-us-image.bin", 0x3D8FC, 0x4

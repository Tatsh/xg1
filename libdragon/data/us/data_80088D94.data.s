.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80088D94
    .incbin "xg1-us-image.bin", 0x3D994, 0xC

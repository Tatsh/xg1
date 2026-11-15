.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80088C54
    .incbin "xg1-us-image.bin", 0x3D854, 0xC

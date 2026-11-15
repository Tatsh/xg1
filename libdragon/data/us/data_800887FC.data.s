.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800887FC
    .incbin "xg1-us-image.bin", 0x3D3FC, 0x4

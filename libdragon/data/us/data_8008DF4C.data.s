.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008DF4C
    .incbin "xg1-us-image.bin", 0x42B4C, 0x4

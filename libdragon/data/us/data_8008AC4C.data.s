.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008AC4C
    .incbin "xg1-us-image.bin", 0x3F84C, 0x4

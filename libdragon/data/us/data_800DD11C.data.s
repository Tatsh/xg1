.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800DD11C
    .incbin "xg1-us-image.bin", 0x91D1C, 0x4

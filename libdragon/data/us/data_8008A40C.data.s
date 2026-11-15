.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008A40C
    .incbin "xg1-us-image.bin", 0x3F00C, 0x4

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8008AD24
    .incbin "xg1-us-image.bin", 0x3F924, 0xC

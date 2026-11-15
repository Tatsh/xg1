.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80090114
    .incbin "xg1-us-image.bin", 0x44D14, 0xC

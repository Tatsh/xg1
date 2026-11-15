.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80084D64
    .incbin "xg1-us-image.bin", 0x39964, 0xC

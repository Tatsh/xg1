.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80087BA4
    .incbin "xg1-us-image.bin", 0x3C7A4, 0xC

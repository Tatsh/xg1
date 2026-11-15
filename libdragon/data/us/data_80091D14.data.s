.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80091D14
    .incbin "xg1-us-image.bin", 0x46914, 0xC

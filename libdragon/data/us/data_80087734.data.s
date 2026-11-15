.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80087734
    .incbin "xg1-us-image.bin", 0x3C334, 0xC

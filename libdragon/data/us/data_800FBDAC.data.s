.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800FBDAC
    .incbin "xg1-us-image.bin", 0xB09AC, 0x4

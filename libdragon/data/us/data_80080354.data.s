.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80080354
    .incbin "xg1-us-image.bin", 0x34F54, 0xC

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007D9B8
    .incbin "xg1-us-image.bin", 0x325B8, 0x8

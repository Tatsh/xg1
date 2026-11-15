.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007D4D8
    .incbin "xg1-us-image.bin", 0x320D8, 0x8

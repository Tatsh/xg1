.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007D418
    .incbin "xg1-us-image.bin", 0x32018, 0x8

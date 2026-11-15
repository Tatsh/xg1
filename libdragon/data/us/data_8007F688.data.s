.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007F688
    .incbin "xg1-us-image.bin", 0x34288, 0x8

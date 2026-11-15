.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007D72C
    .incbin "xg1-us-image.bin", 0x3232C, 0x4

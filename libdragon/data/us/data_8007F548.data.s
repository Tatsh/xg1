.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007F548
    .incbin "xg1-us-image.bin", 0x34148, 0x8

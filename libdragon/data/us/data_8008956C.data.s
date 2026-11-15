.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008956C
    .incbin "xg1-us-image.bin", 0x3E16C, 0x4

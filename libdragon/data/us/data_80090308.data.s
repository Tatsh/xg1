.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80090308
    .incbin "xg1-us-image.bin", 0x44F08, 0x8

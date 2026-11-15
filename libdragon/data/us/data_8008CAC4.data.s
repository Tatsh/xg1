.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8008CAC4
    .incbin "xg1-us-image.bin", 0x416C4, 0xC

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8008EAB8
    .incbin "xg1-us-image.bin", 0x436B8, 0x8

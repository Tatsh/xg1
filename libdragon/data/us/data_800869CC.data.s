.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800869CC
    .incbin "xg1-us-image.bin", 0x3B5CC, 0x4

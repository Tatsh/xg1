.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800916BC
    .incbin "xg1-us-image.bin", 0x462BC, 0x4

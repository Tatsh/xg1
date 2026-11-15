.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8004E1EC
    .incbin "xg1-us-image.bin", 0x2DEC, 0x4

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800A13AC
    .incbin "xg1-us-image.bin", 0x55FAC, 0x4

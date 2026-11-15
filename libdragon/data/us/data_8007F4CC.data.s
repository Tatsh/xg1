.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007F4CC
    .incbin "xg1-us-image.bin", 0x340CC, 0x4

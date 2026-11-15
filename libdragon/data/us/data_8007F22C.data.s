.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007F22C
    .incbin "xg1-us-image.bin", 0x33E2C, 0x4

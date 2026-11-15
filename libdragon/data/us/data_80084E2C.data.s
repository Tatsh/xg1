.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80084E2C
    .incbin "xg1-us-image.bin", 0x39A2C, 0x4

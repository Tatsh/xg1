.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8005BA2C
    .incbin "xg1-us-image.bin", 0x1062C, 0x4

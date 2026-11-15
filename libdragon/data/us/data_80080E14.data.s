.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80080E14
    .incbin "xg1-us-image.bin", 0x35A14, 0xC

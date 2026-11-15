.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8007F214
    .incbin "xg1-us-image.bin", 0x33E14, 0xC

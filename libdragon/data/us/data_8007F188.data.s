.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007F188
    .incbin "xg1-us-image.bin", 0x33D88, 0x8

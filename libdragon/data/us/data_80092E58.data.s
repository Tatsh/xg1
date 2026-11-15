.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80092E58
    .incbin "xg1-us-image.bin", 0x47A58, 0x8

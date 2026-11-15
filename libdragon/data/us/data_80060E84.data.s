.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80060E84
    .incbin "xg1-us-image.bin", 0x15A84, 0x4

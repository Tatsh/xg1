.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800A5134
    .incbin "xg1-us-image.bin", 0x59D34, 0x4

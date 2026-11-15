.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800660B4
    .incbin "xg1-us-image.bin", 0x1ACB4, 0x4

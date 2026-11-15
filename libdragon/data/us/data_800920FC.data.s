.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800920FC
    .incbin "xg1-us-image.bin", 0x46CFC, 0x4

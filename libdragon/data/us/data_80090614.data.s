.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80090614
    .incbin "xg1-us-image.bin", 0x45214, 0xC

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008DDFC
    .incbin "xg1-us-image.bin", 0x429FC, 0x4

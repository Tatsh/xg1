.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008A3BC
    .incbin "xg1-us-image.bin", 0x3EFBC, 0x4

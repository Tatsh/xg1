.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8006A3BC
    .incbin "xg1-us-image.bin", 0x1EFBC, 0x4

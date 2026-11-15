.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80084CFC
    .incbin "xg1-us-image.bin", 0x398FC, 0x4

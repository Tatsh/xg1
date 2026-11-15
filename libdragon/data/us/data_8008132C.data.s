.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008132C
    .incbin "xg1-us-image.bin", 0x35F2C, 0x4

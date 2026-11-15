.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007E38C
    .incbin "xg1-us-image.bin", 0x32F8C, 0x4

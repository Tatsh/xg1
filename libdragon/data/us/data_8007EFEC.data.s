.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007EFEC
    .incbin "xg1-us-image.bin", 0x33BEC, 0x4

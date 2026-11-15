.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007C608
    .incbin "xg1-us-image.bin", 0x31208, 0x8

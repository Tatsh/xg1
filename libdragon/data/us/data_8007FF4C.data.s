.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007FF4C
    .incbin "xg1-us-image.bin", 0x34B4C, 0x4

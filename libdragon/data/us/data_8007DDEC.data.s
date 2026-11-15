.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007DDEC
    .incbin "xg1-us-image.bin", 0x329EC, 0x4

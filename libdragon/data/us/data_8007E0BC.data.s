.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007E0BC
    .incbin "xg1-us-image.bin", 0x32CBC, 0x4

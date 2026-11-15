.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8007D564
    .incbin "xg1-us-image.bin", 0x32164, 0xC

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800DAFFC
    .incbin "xg1-us-image.bin", 0x8FBFC, 0x4

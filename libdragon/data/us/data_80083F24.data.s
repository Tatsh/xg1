.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80083F24
    .incbin "xg1-us-image.bin", 0x38B24, 0xC

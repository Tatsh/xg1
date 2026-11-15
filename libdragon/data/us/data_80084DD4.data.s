.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80084DD4
    .incbin "xg1-us-image.bin", 0x399D4, 0xC

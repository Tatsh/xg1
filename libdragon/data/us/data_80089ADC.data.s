.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80089ADC
    .incbin "xg1-us-image.bin", 0x3E6DC, 0x4

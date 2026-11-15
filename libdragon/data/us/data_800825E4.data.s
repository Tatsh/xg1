.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800825E4
    .incbin "xg1-us-image.bin", 0x371E4, 0xC

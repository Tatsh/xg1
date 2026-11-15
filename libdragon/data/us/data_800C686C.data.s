.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800C686C
    .incbin "xg1-us-image.bin", 0x7B46C, 0x4

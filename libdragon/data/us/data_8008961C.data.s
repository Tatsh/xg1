.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008961C
    .incbin "xg1-us-image.bin", 0x3E21C, 0x4

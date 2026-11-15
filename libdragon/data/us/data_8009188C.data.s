.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8009188C
    .incbin "xg1-us-image.bin", 0x4648C, 0x4

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800E21EC
    .incbin "xg1-us-image.bin", 0x96DEC, 0x4

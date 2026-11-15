.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8009070C
    .incbin "xg1-us-image.bin", 0x4530C, 0x4

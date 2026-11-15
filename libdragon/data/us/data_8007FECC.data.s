.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8007FECC
    .incbin "xg1-us-image.bin", 0x34ACC, 0x4

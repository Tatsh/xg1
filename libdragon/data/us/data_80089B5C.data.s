.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80089B5C
    .incbin "xg1-us-image.bin", 0x3E75C, 0x4

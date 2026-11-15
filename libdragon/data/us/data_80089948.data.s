.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_80089948
    .incbin "xg1-us-image.bin", 0x3E548, 0x38

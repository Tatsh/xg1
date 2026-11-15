.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007CF98
    .incbin "xg1-us-image.bin", 0x31B98, 0x8

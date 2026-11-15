.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80105834
    .incbin "xg1-us-image.bin", 0xBA434, 0x4

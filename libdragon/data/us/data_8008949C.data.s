.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008949C
    .incbin "xg1-us-image.bin", 0x3E09C, 0x4

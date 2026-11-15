.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8008C738
    .incbin "xg1-us-image.bin", 0x41338, 0x8

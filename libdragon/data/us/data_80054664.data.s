.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80054664
    .incbin "xg1-us-image.bin", 0x9264, 0x4

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80092194
    .incbin "xg1-us-image.bin", 0x46D94, 0xC

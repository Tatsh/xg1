.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80085E7C
    .incbin "xg1-us-image.bin", 0x3AA7C, 0x4

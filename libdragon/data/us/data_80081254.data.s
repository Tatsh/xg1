.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80081254
    .incbin "xg1-us-image.bin", 0x35E54, 0xC

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8005E534
    .incbin "xg1-us-image.bin", 0x13134, 0x4

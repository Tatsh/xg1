.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_800888C8
    .incbin "xg1-us-image.bin", 0x3D4C8, 0x8

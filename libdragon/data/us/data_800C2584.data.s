.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800C2584
    .incbin "xg1-us-image.bin", 0x77184, 0x4

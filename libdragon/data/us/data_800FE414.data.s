.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800FE414
    .incbin "xg1-us-image.bin", 0xB3014, 0x4

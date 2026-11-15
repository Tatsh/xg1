.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800519A4
    .incbin "xg1-us-image.bin", 0x65A4, 0x4

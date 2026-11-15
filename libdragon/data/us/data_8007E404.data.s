.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8007E404
    .incbin "xg1-us-image.bin", 0x33004, 0x6C

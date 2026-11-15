.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel D_8007EFA8
    .incbin "xg1-us-image.bin", 0x33BA8, 0x8

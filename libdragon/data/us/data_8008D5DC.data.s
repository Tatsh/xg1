.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008D5DC
    .incbin "xg1-us-image.bin", 0x421DC, 0x4

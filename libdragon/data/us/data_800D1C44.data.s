.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800D1C44
    .incbin "xg1-us-image.bin", 0x86844, 0x4

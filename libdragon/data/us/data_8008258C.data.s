.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8008258C
    .incbin "xg1-us-image.bin", 0x3718C, 0x4

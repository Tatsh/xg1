.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800915CC
    .incbin "xg1-us-image.bin", 0x461CC, 0x4

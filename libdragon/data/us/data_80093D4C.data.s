.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_80093D4C
    .incbin "xg1-us-image.bin", 0x4894C, 0x4

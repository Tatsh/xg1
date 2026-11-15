.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80093284
    .incbin "xg1-us-image.bin", 0x47E84, 0xC

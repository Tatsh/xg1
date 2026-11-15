.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80061124
    .incbin "xg1-us-image.bin", 0x15D24, 0x4

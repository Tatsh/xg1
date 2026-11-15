.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800C44B4
    .incbin "xg1-us-image.bin", 0x790B4, 0x4

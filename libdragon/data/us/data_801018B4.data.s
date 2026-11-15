.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_801018B4
    .incbin "xg1-us-image.bin", 0xB64B4, 0x4

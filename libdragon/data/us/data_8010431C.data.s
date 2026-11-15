.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_8010431C
    .incbin "xg1-us-image.bin", 0xB8F1C, 0x4

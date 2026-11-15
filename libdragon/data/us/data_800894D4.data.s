.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800894D4
    .incbin "xg1-us-image.bin", 0x3E0D4, 0xC

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800FEFA4
    .incbin "xg1-us-image.bin", 0xB3BA4, 0x4

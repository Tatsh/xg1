.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800F5E54
    .incbin "xg1-us-image.bin", 0xAAA54, 0x4

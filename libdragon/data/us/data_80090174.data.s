.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_80090174
    .incbin "xg1-us-image.bin", 0x44D74, 0xC

.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_800FC9F4
    .incbin "xg1-us-image.bin", 0xB15F4, 0x4

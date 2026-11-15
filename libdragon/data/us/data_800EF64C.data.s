.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0xC

dlabel D_800EF64C
    .incbin "xg1-us-image.bin", 0xA424C, 0x4

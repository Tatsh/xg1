.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel g_adRspAudioDataMicrocode
dlabel g_adRspAudioDataMicrocode
    .incbin "xg1-us-image.bin", 0x4C6F8, 0x2C0
dlabel g_adRspDefaultGraphicsDataMicrocode
dlabel g_adRspDefaultGraphicsDataMicrocode
    .incbin "xg1-us-image.bin", 0x4C9B8, 0x1800
dlabel g_RspAlternateGraphicsDataMicrocode
dlabel g_RspAlternateGraphicsDataMicrocode
    .incbin "xg1-us-image.bin", 0x4E1B8, 0x800

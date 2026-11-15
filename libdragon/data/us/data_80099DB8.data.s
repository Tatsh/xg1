.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x8

dlabel g_anSineQuarterWave
    .incbin "xg1-us-image.bin", 0x4E9B8, 0x7FE

dlabel D_8009A5B6
dlabel D_8009A5B6
    .incbin "xg1-us-image.bin", 0x4F1B6, 0x2

dlabel __osHwIntTable
    .incbin "xg1-us-image.bin", 0x4F1B8, 0x20

    .incbin "xg1-us-image.bin", 0x4F1EC, 0xC

dlabel g_adOsThreadTail
    .incbin "xg1-us-image.bin", 0x4F1F8, 0x8

dlabel __osRunQueue
    .word g_adOsThreadTail

dlabel g_pOsActiveThreadList
    .word g_adOsThreadTail

dlabel __osRunningThread
    .incbin "xg1-us-image.bin", 0x4F208, 0x4

dlabel __osFaultedThread
    .incbin "xg1-us-image.bin", 0x4F20C, 0xC

dlabel g_pTimerListSentinel
    .word D_8015F608
    .incbin "xg1-us-image.bin", 0x4F21C, 0xC

dlabel g_pAudioDriver
    .incbin "xg1-us-image.bin", 0x4F228, 0x10

dlabel g_anAlFxSmallRoomParameters
    .incbin "xg1-us-image.bin", 0x4F238, 0x68

dlabel g_anAlFxBigRoomParameters
    .incbin "xg1-us-image.bin", 0x4F2A0, 0x88

dlabel g_anAlFxEchoParameters
    .incbin "xg1-us-image.bin", 0x4F328, 0x28

dlabel g_anAlFxChorusParameters
    .incbin "xg1-us-image.bin", 0x4F350, 0x28

dlabel g_anAlFxFlangeParameters
    .incbin "xg1-us-image.bin", 0x4F378, 0x28

dlabel g_anAlFxNullParameters
    .incbin "xg1-us-image.bin", 0x4F3A0, 0x28

dlabel g_asAudioEqualPowerTable
    .incbin "xg1-us-image.bin", 0x4F3C8, 0xFE

dlabel D_8009A8C6
dlabel D_8009A8C6
    .incbin "xg1-us-image.bin", 0x4F4C6, 0x2

dlabel D_8009A8C8
    .incbin "xg1-us-image.bin", 0x4F4C8, 0x40

dlabel g_bAiDmaAddressAdjustmentPending
    .incbin "xg1-us-image.bin", 0x4F508, 0x10

    .incbin "xg1-us-image.bin", 0x4F534, 0x4

dlabel g_adViContexts
    .incbin "xg1-us-image.bin", 0x4F538, 0x30

dlabel D_8009A968
    .incbin "xg1-us-image.bin", 0x4F568, 0x30

dlabel g_pCurrentVideoContext
    .word g_adViContexts

dlabel g_pViNextContext
    .word D_8009A968
    .incbin "xg1-us-image.bin", 0x4F5A0, 0xA8

dlabel g_adViNtscBootstrapMode
    .incbin "xg1-us-image.bin", 0x4F648, 0x460

dlabel g_adViPalBootstrapMode
    .incbin "xg1-us-image.bin", 0x4FAA8, 0x460

dlabel g_adViMpalBootstrapMode
    .incbin "xg1-us-image.bin", 0x4FF08, 0x3C0

dlabel g_nSiAccessQueueInitialized
    .incbin "xg1-us-image.bin", 0x502C8, 0x10

dlabel g_nControllerInterfaceInitialized
    .incbin "xg1-us-image.bin", 0x502D8, 0x10

dlabel g_adViNtscLan1Mode
    .incbin "xg1-us-image.bin", 0x502E8, 0x50

dlabel g_adViPalLan1Mode
    .incbin "xg1-us-image.bin", 0x50338, 0x50

dlabel g_adViMpalLan1Mode
    .incbin "xg1-us-image.bin", 0x50388, 0x50

dlabel g_pRegisteredPiHandleList
    .incbin "xg1-us-image.bin", 0x503F4, 0x4

dlabel g_apPiDomainTimingCache
    .word g_piCartridgeHandle
    .word g_piDiskDriveHandle
    .incbin "xg1-us-image.bin", 0x50400, 0x8

dlabel g_nPiAccessQueueInitialized
    .incbin "xg1-us-image.bin", 0x50408, 0x10

.align 2

dlabel g_szPrintfSpaces
    .incbin "xg1-us-image.bin", 0x50418, 0x21
    /* 202020202020202020202020202020202020202020202020202020202020202000000000 */
.align 2

.align 2

dlabel g_szPrintfZeros
    .incbin "xg1-us-image.bin", 0x5043C, 0x21
    /* 303030303030303030303030303030303030303030303030303030303030303000000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x50460, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x50464, 0x1
    /* 00000000 */
.align 2

dlabel g_szPrintfDigitsLower
    .incbin "xg1-us-image.bin", 0x50468, 0x14

.align 2

dlabel g_szPrintfDigitsUpper
    .incbin "xg1-us-image.bin", 0x5047C, 0x11
    /* 3031323334353637383941424344454600000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x50490, 0x1
    /* 00000000 */
.align 2
.align 2
    .incbin "xg1-us-image.bin", 0x50494, 0x1
    /* 00000000 */
.align 2

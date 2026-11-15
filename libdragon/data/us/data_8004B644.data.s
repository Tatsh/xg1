.include "macro.inc"

.section .data, "wa"
.balign 16
.space 0x4

dlabel D_8004B644
    .incbin "xg1-us-image.bin", 0x244, 0x4

dlabel g_dwFontDatabaseRomAddress
    .incbin "xg1-us-image.bin", 0x248, 0x4

dlabel g_dwFontDatabaseRomSize
    .incbin "xg1-us-image.bin", 0x24C, 0x4

dlabel g_dwPermanentResourceArchiveRomOffset
    .incbin "xg1-us-image.bin", 0x250, 0x8

dlabel g_dwSoundEffectControlRomAddress
    .incbin "xg1-us-image.bin", 0x258, 0x4

dlabel g_dwSoundEffectControlRomBytes
    .incbin "xg1-us-image.bin", 0x25C, 0x4

dlabel g_dwSoundEffectSampleRomAddress
    .incbin "xg1-us-image.bin", 0x260, 0x8

dlabel g_dwMusicControlRomAddress
    .incbin "xg1-us-image.bin", 0x268, 0x4

dlabel g_dwMusicControlRomBytes
    .incbin "xg1-us-image.bin", 0x26C, 0x4

dlabel g_dwMusicSampleRomAddress
    .incbin "xg1-us-image.bin", 0x270, 0x8

dlabel g_dwSequenceArchiveRomAddress
    .incbin "xg1-us-image.bin", 0x278, 0x8

dlabel g_dwSharedLevelResourceRomAddress
    .incbin "xg1-us-image.bin", 0x280, 0x8

dlabel g_adTournamentBracketBackgroundAssets
    .incbin "xg1-us-image.bin", 0x288, 0x10

dlabel g_adRaceHudAssetDescriptors
    .incbin "xg1-us-image.bin", 0x298, 0x10

dlabel g_adScenePresentationCommonAsset
    .incbin "xg1-us-image.bin", 0x2A8, 0x10

dlabel g_adScenePresentationExpandedAsset
    .incbin "xg1-us-image.bin", 0x2B8, 0x10

dlabel g_adScenePresentationSpinningAsset
    .incbin "xg1-us-image.bin", 0x2C8, 0x10

dlabel g_adScenePresentationSwayAsset
    .incbin "xg1-us-image.bin", 0x2D8, 0x10

dlabel g_adLevelResourceRomAddresses
    .incbin "xg1-us-image.bin", 0x408, 0x48

dlabel g_adLevelSecondaryResourceRomAddresses
    .incbin "xg1-us-image.bin", 0x450, 0x48

dlabel kSecondaryRuntimeCompressedRomOffset
    .incbin "xg1-us-image.bin", 0x498, 0x8

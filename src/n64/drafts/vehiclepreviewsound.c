#include "n64/drafts/selectionpanel.h"
#include "n64/drafts/vehicleselectioninit.h"

#define PREVIEW_SOUND_MIN(first, second) ((first) <= (second) ? (first) : (second))

enum {
    PREVIEW_SOUND_CENTER_PAN = 64,
    PREVIEW_SOUND_PRIORITY = 127,
    PREVIEW_SOUND_VOLUME_STEP = 2048,
    PREVIEW_SOUND_LONG_PERIOD = 150,
    PREVIEW_SOUND_LONG_PEAK = 75,
    PREVIEW_SOUND_LONG_GAIN = 437,
    PREVIEW_SOUND_SHORT_PERIOD = 110,
    PREVIEW_SOUND_SHORT_PEAK = 37,
    PREVIEW_SOUND_SHORT_REFLECTION = 74,
    PREVIEW_SOUND_SHORT_GAIN = 443,
    PREVIEW_SOUND_SHORT_MULTIPLIER = 2,
    PREVIEW_SOUND_OPACITY_DIVISOR = 320
};

#define PREVIEW_SOUND_INITIAL_PITCH 1.0f
#define PREVIEW_SOUND_PAN_SCALE (127.0f / 640.0f)
#define PREVIEW_SOUND_PAN_MAXIMUM 127.0f

s32 HandleVehicleSelectionPreviewSound(s32 event,
                                       SoundEffectSlot *slot,
                                       u32 userData1,
                                       u32 userData2) {
    VehicleSelectionPanel *panel = g_apVehicleSelectionPreviewSoundPanels[userData2];
    s32 volume;
    s32 phase;
    s32 longPulse;
    s32 shortPulse;
    s32 difference;

    switch (event) {
    case SOUND_EFFECT_CALLBACK_START:
        slot->pan = PREVIEW_SOUND_CENTER_PAN;
        slot->volumeFixed16 = 0;
        slot->effectsMix = 0;
        slot->priority = PREVIEW_SOUND_PRIORITY;
        slot->pitchMultiplier = PREVIEW_SOUND_INITIAL_PITCH;
        break;
    case SOUND_EFFECT_CALLBACK_UPDATE:
        if (panel) {
            slot->pan =
                PREVIEW_SOUND_MIN((panel->left + panel->right) * PREVIEW_SOUND_PAN_SCALE,
                                  PREVIEW_SOUND_PAN_MAXIMUM) <= 0.0f ?
                    0 :
                    (s32)PREVIEW_SOUND_MIN((panel->left + panel->right) * PREVIEW_SOUND_PAN_SCALE,
                                           PREVIEW_SOUND_PAN_MAXIMUM);
            volume = 0;
            if (panel->state != SELECT_PANEL_READY && !panel->controlsOpen) {
                phase = panel->previewTicks % PREVIEW_SOUND_LONG_PERIOD;
                if (phase - PREVIEW_SOUND_LONG_PEAK >= 0) {
                    longPulse = (PREVIEW_SOUND_LONG_PERIOD - phase) * PREVIEW_SOUND_LONG_GAIN;
                } else {
                    longPulse = phase * PREVIEW_SOUND_LONG_GAIN;
                }
                phase = panel->previewTicks % PREVIEW_SOUND_SHORT_PERIOD;
                if (phase - PREVIEW_SOUND_SHORT_PEAK >= 0) {
                    shortPulse =
                        (PREVIEW_SOUND_SHORT_REFLECTION - phase) * PREVIEW_SOUND_SHORT_GAIN;
                } else {
                    shortPulse = phase * PREVIEW_SOUND_SHORT_GAIN;
                }
                shortPulse *= PREVIEW_SOUND_SHORT_MULTIPLIER;
                volume = longPulse <= shortPulse ? shortPulse : longPulse;
                volume = volume * panel->previewOpacity / PREVIEW_SOUND_OPACITY_DIVISOR;
            }
            if (slot->volumeFixed16 < volume) {
                difference = volume - slot->volumeFixed16;
                slot->volumeFixed16 = difference < PREVIEW_SOUND_VOLUME_STEP ?
                                          slot->volumeFixed16 + difference :
                                          slot->volumeFixed16 + PREVIEW_SOUND_VOLUME_STEP;
            } else {
                difference = slot->volumeFixed16 - volume;
                slot->volumeFixed16 = difference < PREVIEW_SOUND_VOLUME_STEP ?
                                          slot->volumeFixed16 - difference :
                                          slot->volumeFixed16 - PREVIEW_SOUND_VOLUME_STEP;
            }
        } else {
            slot->volumeFixed16 = slot->volumeFixed16 < PREVIEW_SOUND_VOLUME_STEP ?
                                      0 :
                                      slot->volumeFixed16 - PREVIEW_SOUND_VOLUME_STEP;
            if (slot->volumeFixed16 <= 0) {
                return -1;
            }
        }
        break;
    }
    return 0;
}

#ifndef XG1_N64_CONTACTEFFECT_H
#define XG1_N64_CONTACTEFFECT_H

/**
 * @file
 * Racer contact effect object, its display lists, and its update and render routines.
 */

#include "n64/graphics/matrix.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender_types.h"

/** Contact-effect animation phases established by its updater. */
enum {
    CONTACT_EFFECT_IDLE = 0,    /*!< Wait for an eligible racer contact. */
    CONTACT_EFFECT_CONTACT = 1, /*!< Refresh contact direction and increase fade weight. */
    CONTACT_EFFECT_FADING = 2   /*!< Decrease fade weight until returning to idle. */
};

/** Random rendering choices and fixed display-list dimensions. */
enum {
    CONTACT_EFFECT_TURN_DEGREES = 360,     /*!< Exclusive random bound for a full rotation. */
    CONTACT_EFFECT_RED_WHITE = 0,          /*!< Red primitive with white environment. */
    CONTACT_EFFECT_RED_YELLOW = 1,         /*!< Red primitive with yellow environment. */
    CONTACT_EFFECT_YELLOW_WHITE = 2,       /*!< Yellow primitive with white environment. */
    CONTACT_EFFECT_RED_CYAN = 3,           /*!< Red primitive with cyan environment. */
    CONTACT_EFFECT_PALETTE_COUNT = 4,      /*!< Exclusive random bound for the palette. */
    CONTACT_EFFECT_TEXTURE_SCALE = 0x2000, /*!< Texture enable scale for both coordinates. */
    CONTACT_EFFECT_CHANNEL_MAXIMUM = 255,  /*!< Fully enabled eight-bit colour channel. */
    CONTACT_EFFECT_SETUP_COMMANDS = 19,    /*!< Material commands through the end marker. */
    CONTACT_EFFECT_GEOMETRY_COMMANDS = 4   /*!< Quad commands through the end marker. */
};

/** Big-endian opacity storage, written as a word and rendered through its low byte. */
typedef union {
    s32 value;   /*!< Integer opacity interpolated by the updater. */
    u8 bytes[4]; /*!< Byte three supplies primitive alpha on N64. */
} ContactEffectOpacity;

/**
 * Verified 164-byte allocation with three explicitly unfinished words.
 * The constructor and all effect-specific readers and writers do not access these words.
 * Their absence of accesses does not establish padding. Do not allocate or stride this view
 * until inherited scene storage and the three words have been fully interpreted.
 */
typedef struct {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, position, list, and flags. */
    u8 unrecoveredBeforeOrientation[4]; /*!< Unfinished word at 0x24, not inferred padding. */
    f32 orientation[4][4];              /*!< Cached randomised contact orientation at 0x28. */
    RacerState *racer;                  /*!< Racer supplied to the contact-direction helper. */
    f32 direction[3];                   /*!< Normalised contact-segment direction at 0x6c. */
    f32 up[3];                          /*!< Normalised perpendicular axis at 0x78. */
    f32 contactOffset;                  /*!< World distance from racer origin along direction. */
    s32 scaleWeight;              /*!< Fixed-point scale animation, unused by this renderer. */
    s32 phase;                    /*!< Contact-effect animation phase; zero suppresses rendering. */
    u8 unrecoveredAfterPhase[4];  /*!< Unfinished word at 0x90, not inferred padding. */
    s32 fadeWeight;               /*!< Twelve-bit interpolation weight changed by the updater. */
    ContactEffectOpacity opacity; /*!< Word opacity at 0x98 with byte alpha at 0x9b. */
    u8 unrecoveredBeforeFrame[4]; /*!< Unfinished word at 0x9c, not inferred padding. */
    u32 cachedRenderFrame;        /*!< Frame counter of the most recent orientation refresh. */
} RacerContactEffectCandidate;

/** Advance a contact effect through idle, contact, and fading phases.
 * A successful contact orientation starts or refreshes the effect. The rising phase
 * increases its twelve-bit fade weight and interpolates scale and opacity; the falling
 * phase decreases the weight until idle. Idle activation is suppressed for three or
 * more local players.
 * @param object Writable contact effect with an initialised racer pointer.
 * @pre The racer, effect fields, and contact-orientation service are valid.
 * @ghidraAddress USA: 0x80105f44
 */
void UpdateRacerContactEffect(RacerContactEffectCandidate *object);

/**
 * Contact-effect material setup, including its texture load and terminating command.
 * @ghidraAddress USA: 0x80111670
 */
extern Gfx g_adRacerContactEffectSetup[CONTACT_EFFECT_SETUP_COMMANDS];
/**
 * Four-vertex quad display list, with two triangles and a terminating command.
 * @ghidraAddress USA: 0x80111748
 */
extern Gfx g_adRacerContactEffectGeometry[CONTACT_EFFECT_GEOMETRY_COMMANDS];

/**
 * Generate a deferred contact-effect list and one camera-relative modelview matrix.
 * Idle phase or an entirely zero direction emits only an end marker. Otherwise refresh the
 * randomised orientation once per frame, pack a matrix in the selected scene bank, choose a
 * palette on every draw, and emit the material, colours, texture scale, geometry, and end marker.
 * @param camera Valid camera position; its remaining state is not read.
 * @param object Writable original allocation with finite direction, up, and position components.
 * @param bufferIndex Matrix bank in the range zero through SCENE_MATRIX_BANK_COUNT minus one.
 * @pre The display-list arena and next scene-matrix slot have sufficient writable space.
 * Matrix and random services are initialised. Cached orientation is valid when the frame
 * counter already matches. Input objects and generated graphics storage do not overlap.
 * @ghidraAddress USA: 0x80106098
 */
void RenderRacerContactEffect(const RacerCameraState *camera,
                              RacerContactEffectCandidate *object,
                              s32 bufferIndex);

#endif

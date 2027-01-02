#ifndef XG1_GRAPHICSMEMORY_H
#define XG1_GRAPHICSMEMORY_H

/**
 * @file
 * Graphics memory of a frame: the scene and menu matrix storage, the command cursors, and the
 * routines that allocate the matrix buffer and the frame contexts.
 */

#include "gbi.h"

/** Scene matrix allocation limits. */
enum {
    SCENE_MATRIX_BANK_COUNT = 2, /*!< Alternating matrix banks per scene matrix slot. */
    SCENE_MATRIX_CAPACITY = 300  /*!< Number of matrix pairs allocated for scene rendering. */
};

/** Two packed RSP matrices selected by the current viewport matrix bank. */
typedef Mtx SceneMatrixPair[SCENE_MATRIX_BANK_COUNT];

/** Menu geometry allocation limits per frame. */
enum {
    MENU_MATRIX_CAPACITY = 256, /*!< Packed RSP matrices available per menu frame. */
    MENU_VERTEX_CAPACITY = 2048 /*!< Vertex records available per menu frame. */
};

/** Menu geometry storage and allocation counters for one buffered frame. */
typedef struct {
    Mtx matrices[MENU_MATRIX_CAPACITY]; /*!< Packed modelview matrices for menu geometry. */
    Vtx vertices[MENU_VERTEX_CAPACITY]; /*!< RSP vertex records for menu geometry. */
    s32 matrixCount;                    /*!< Number of allocated matrix records. */
    s32 vertexCount;                    /*!< Number of allocated vertex records. */
} MenuGraphicsFrame;

/** Current menu frame selected from the two frame buffers.
 * @ghidraAddress USA: 0x80095f54
 */
extern MenuGraphicsFrame *g_pMenuGraphicsFrame;

/** First menu frame buffer, initialised before menu geometry allocation.
 * @ghidraAddress USA: 0x8015c24c
 */
extern MenuGraphicsFrame *g_pMenuGraphicsFrameBuffer0;

/** Second menu frame buffer, initialised before menu geometry allocation.
 * @ghidraAddress USA: 0x8015c250
 */
extern MenuGraphicsFrame *g_pMenuGraphicsFrameBuffer1;

/** Next display-list command destination; command writers advance this pointer.
 * @ghidraAddress USA: 0x801689ec
 */
extern Gfx *g_pGraphicsCommandWriteCursor;

/** Packed orthographic projection loaded by menu and oriented-quad rendering.
 * @ghidraAddress USA: 0x8016a138
 */
extern Mtx g_adMenuOrthographicProjection;

/** Packed identity matrix used by menu display lists.
 * @ghidraAddress USA: 0x801630e8
 */
extern Mtx g_sMenuIdentityMatrix;

/** Alternate graphics allocation cursor shared by display-list and vertex writers.
 * Oriented quads allocate 128 bytes and write only four vertex records. Callers must provide
 * sufficient storage and initialise vertex flag and colour bytes separately when required.
 * @ghidraAddress USA: 0x8016f2c8
 */
extern Gfx *g_pAlternateDisplayListCursor;

/** Base of the allocation of SCENE_MATRIX_CAPACITY scene matrix pairs.
 * @ghidraAddress USA: 0x80175d58
 */
extern SceneMatrixPair *g_pSceneMatrixBufferBase;

/** Current scene matrix allocation base, indexed by matrix count and viewport bank.
 * @ghidraAddress USA: 0x80175c88
 */
extern SceneMatrixPair *g_pSceneMatrixBuffer;

/** Next scene matrix slot; rendering requires a slot below SCENE_MATRIX_CAPACITY.
 * @ghidraAddress USA: 0x801755a4
 */
extern s32 g_nSceneMatrixCount;

/** Allocate scene matrix pairs from the main resource arena and initialise both base pointers.
 * The main resource arena must be initialised with sufficient free storage.
 * @ghidraAddress USA: 0x8004eabc
 */
void AllocateSceneMatrixBuffer(void);

/** Base of the 0x3a760-byte graphics frame-context allocation from the main resource arena.
 * @ghidraAddress USA: 0x80177288
 */
extern void *g_pDoubleBufferedGraphicsTaskMemory;

/** Allocate 0x3a760 bytes for graphics frame contexts from the main resource arena.
 * The main resource arena must be initialised with sufficient free storage.
 * @ghidraAddress USA: 0x800519a8
 */
void AllocateGraphicsFrameContexts(void);

#endif

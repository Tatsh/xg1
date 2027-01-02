#ifndef XG1_N64_GRAPHICSTASKSUBMIT_H
#define XG1_N64_GRAPHICSTASKSUBMIT_H

/**
 * @file
 * Submission of a graphics frame as an RSP task, with the microcode and RSP buffers it uses.
 */

#include "n64/runtime/raceworker_types.h"

/** Graphics task microcode selection and buffer dimensions. */
enum {
    RACE_OPTION_ALTERNATE_RSP_GRAPHICS_MICROCODE =
        0x10,                             /*!< Select the alternate microcode pair. */
    GRAPHICS_MICROCODE_DATA_BYTES = 2048, /*!< Graphics microcode data size. */
    GRAPHICS_DRAM_STACK_BYTES = 1024      /*!< RSP task DRAM stack size. */
};

/** Alternate RSP graphics microcode text selected by a runtime option.
 * @ghidraAddress USA: 0x8007b480
 */
extern u64 g_RspAlternateGraphicsTextMicrocode[];

/** Alternate RSP graphics microcode data.
 * @ghidraAddress USA: 0x800995b8
 */
extern u64 g_RspAlternateGraphicsDataMicrocode[];

/** RSP graphics task DRAM stack.
 * @ghidraAddress USA: 0x80184000
 */
extern u64 g_RspGraphicsDramStack[];

/** Start of the RSP graphics output buffer.
 * @ghidraAddress USA: 0x80186238
 */
extern u64 g_RspGraphicsOutputBuffer[];

/** End of the RSP graphics output buffer.
 * @ghidraAddress USA: 0x801a6238
 */
extern u64 g_RspGraphicsOutputBufferEnd[];

/** RSP graphics task yield buffer.
 * @ghidraAddress USA: 0x80153dc0
 */
extern u64 g_RspGraphicsYieldBuffer[];

/** Build and start a graphics task from the current display-list cursor.
 * The task descriptor begins at frame offset 0x10 and the display list at 0x58.
 * @param frame Writable graphics frame with a valid command buffer.
 * @return Pointer to the frame's task descriptor.
 * @pre All RSP buffers and microcode are resident; the command cursor is within the frame.
 * @ghidraAddress USA: 0x8006d824
 */
OSTask *SubmitGraphicsTaskFromDisplayList(RaceWorkerGraphicsFrameCandidate *frame);

#endif

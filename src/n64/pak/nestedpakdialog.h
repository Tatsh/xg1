#ifndef XG1_N64_NESTEDPAKDIALOG_H
#define XG1_N64_NESTEDPAKDIALOG_H

/**
 * @file
 * Synchronous Controller Pak dialog run through nested frontend operations.
 */

#include "n64/frontend/menu.h"

/**
 * Existing Controller Pak dialog screen descriptor passed to the nested operation dispatcher.
 * Its callback prefix selects dialog initialisation, release, update, and rendering.
 * The descriptor is forwarded by address; this interface does not allocate or stride descriptors.
 * @ghidraAddress USA: 0x800975b4
 */
extern MenuScreenDescriptor g_adControllerPakDialogScreen;

/**
 * Push a localised dialog request and run nested frontend operations synchronously.
 * Write the request above the current stack index, preserving its other words. Initialise its
 * response to negative one, increment the index, and dispatch the dialog screen. After dispatch,
 * reread the current index and return the response from the following record. The dispatcher
 * normally pops the dialog; an altered return index can select another record's response.
 * @param textId Localised body string identifier, forwarded unchanged.
 * @param port Zero-based controller port for the generated first substitution, normally 0..3.
 * @param firstButtonTextId First localised button identifier, or zero for no button.
 * @param secondButtonTextId Second localised button identifier, or zero for no button.
 * @param thirdButtonTextId Third localised button identifier, or zero for no button.
 * @param secondTextArgument Optional second wide-string substitution, or null.
 * @param thirdTextArgument Optional third wide-string substitution, or null.
 * @return Response word selected after dispatch, normally a zero-based button index.
 * Negative one remains possible when the selected record has no response.
 * @pre The six-record stack has capacity above the current index. The index after dispatch plus
 * one also selects a valid record. Screen, scheduler, and controller services are initialised and
 * eventually complete the nested operation. Nonnull substitution strings remain terminated and
 * accessible throughout dispatch. No identifier, port, or capacity validation occurs here.
 * @ghidraAddress USA: 0x80071448
 */
s32 RunNestedControllerPakDialog(u32 textId,
                                 s32 port,
                                 u32 firstButtonTextId,
                                 u32 secondButtonTextId,
                                 u32 thirdButtonTextId,
                                 const u16 *secondTextArgument,
                                 const u16 *thirdTextArgument);

#endif

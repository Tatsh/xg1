#include "n64/frontend/menu.h"
#include "n64/results/resultnameentry.h"
#include "n64/save/saveprofile.h"

void HandleEntrantNameEntryResult(s32 accepted, void *context) {
    SelectionProfilePrefixCandidate *profile = context;
    s32 index;

    if (accepted) {
        if (profile->identity.name[0] != 0) {
            for (index = 0; profile->identity.name[index] != 0; index++) {
                if (profile->identity.name[index] != ' ') {
                    break;
                }
            }
            if (profile->identity.name[index] != 0) {
                goto name_ready;
            }
        }
        profile->identity.name[0] = 'A';
        profile->identity.name[1] = 'n';
        profile->identity.name[2] = 'o';
        profile->identity.name[3] = 'n';
        profile->identity.name[4] = '.';

    name_ready:
        profile->identity.nameConfirmed = 1;
        if (g_pResultRecordNameEntryTarget) {
            index = 0;
            while (profile->identity.name[index] != 0) {
                g_pResultRecordNameEntryTarget[index] = profile->identity.name[index];
                index++;
            }
            g_pResultRecordNameEntryTarget[index] = 0;
        }
    }
    g_nFrontendControllerPortOverride = -1;
}

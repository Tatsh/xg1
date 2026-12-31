#include "n64/graphics/lighting.h"

/* Equal signed-byte components approximate the unit diagonal scaled by 127. */
enum { LIGHT_DIRECTION_DIAGONAL_COMPONENT = 73 };

void InitializeSevenDirectionalLights(Lights7 *lights) {
    s32 i;

    lights->a.l.col[0] = 0;
    lights->a.l.col[1] = 0;
    lights->a.l.col[2] = 0;
    lights->a.l.colc[0] = 0;
    lights->a.l.colc[1] = 0;
    lights->a.l.colc[2] = 0;
    for (i = 0; i < NUMLIGHTS_7; ++i) {
        lights->l[i].l.col[0] = 0;
        lights->l[i].l.col[1] = 0;
        lights->l[i].l.col[2] = 0;
        lights->l[i].l.colc[0] = 0;
        lights->l[i].l.colc[1] = 0;
        lights->l[i].l.colc[2] = 0;
        lights->l[i].l.dir[0] = LIGHT_DIRECTION_DIAGONAL_COMPONENT;
        lights->l[i].l.dir[1] = LIGHT_DIRECTION_DIAGONAL_COMPONENT;
        lights->l[i].l.dir[2] = LIGHT_DIRECTION_DIAGONAL_COMPONENT;
    }
}

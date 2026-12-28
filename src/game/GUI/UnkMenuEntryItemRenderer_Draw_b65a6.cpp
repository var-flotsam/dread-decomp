// The debug, legend and scroll menu entry item renderers' units (GUI::CDebugMenuEntryItemRenderer,
// GUI::CLegendMenuEntryItemRenderer, GUI::CScrollMenuEntryItemRenderer): pass their arguments on to
// fn_71011d9e90 when the last flag is set, else to fn_71011cff5c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/UnkTU2747.h"
#include "types.h"

void* fn_7100affb94(UnkDisplayContainer_l1d9e90* self, s32 stage_key, void* point, bool d, bool all, bool f) {
    if (f)
        return fn_71011d9e90(self, stage_key, point, d, all, true);
    return fn_71011cff5c(self, stage_key, point, d, all, false);
}

void* fn_7100b33814(UnkDisplayContainer_l1d9e90* self, s32 stage_key, void* point, bool d, bool all, bool f) {
    if (f)
        return fn_71011d9e90(self, stage_key, point, d, all, true);
    return fn_71011cff5c(self, stage_key, point, d, all, false);
}

void* fn_7100b75ae8(UnkDisplayContainer_l1d9e90* self, s32 stage_key, void* point, bool d, bool all, bool f) {
    if (f)
        return fn_71011d9e90(self, stage_key, point, d, all, true);
    return fn_71011cff5c(self, stage_key, point, d, all, false);
}

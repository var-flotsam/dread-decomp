// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): sets the transport's area and target
// scenario, takes the target's "#GUI_TRANSPORT_*" label and moves to state 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CStrId;

// The unit's "#GUI_TRANSPORT_*" label ids, one per scenario.
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d18;  // aqua
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d20;  // cave
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d28;  // forest
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d30;  // lab
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d38;  // magma
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d40;  // quarantine
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d48;  // sanctuary
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d50;  // shipyard
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172762d58;  // sky base

struct UnkGlobalMapTransport_lb2aa4c {
    u8 pad_0x0[0x588];
    s32 state;  // 0x588
    u8 pad_0x58c[0x6f8 - 0x58c];
    CStrId area;    // 0x6f8
    CStrId target;  // 0x700
    CStrId label;   // 0x708
};
static_assert(__builtin_offsetof(UnkGlobalMapTransport_lb2aa4c, label) == 0x708, "layout");

void fn_7100b2aa4c(UnkGlobalMapTransport_lb2aa4c* self, const CStrId& area, const CStrId& target) {
    self->area = area;
    self->target = target;
    // An unknown scenario leaves the label as it is.
    if (self->target.data == g_unk_71727c8000.data)
        self->label = g_unk_7172762d18;
    else if (self->target.data == g_unk_71727c7fe8.data)
        self->label = g_unk_7172762d20;
    else if (self->target.data == g_unk_71727c8008.data)
        self->label = g_unk_7172762d28;
    else if (self->target.data == g_unk_71727c7ff8.data)
        self->label = g_unk_7172762d30;
    else if (self->target.data == g_unk_71727c7ff0.data)
        self->label = g_unk_7172762d38;
    else if (self->target.data == g_unk_71727c8010.data)
        self->label = g_unk_7172762d40;
    else if (self->target.data == g_unk_71727c8018.data)
        self->label = g_unk_7172762d48;
    else if (self->target.data == g_unk_71727c8020.data)
        self->label = g_unk_7172762d50;
    else if (self->target.data == g_unk_71727c8028.data)
        self->label = g_unk_7172762d58;
    self->state = 2;
}

// Unit 441 (tools/tu_map.py, 0x710035d4e0, no class hint): two identical releases of a pair of render
// items. When both are set, a unit-wide count of live pairs drops by one and each item is handed back
// to the render manager's pool (fn_71002199d8, layer 0) and cleared, the second first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderItemPair_b64a2.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU441.h"
#include "types.h"

static inline void ReleasePair(UnkRenderItemPair_b64a2* self) {
    if (self->second && self->first) {
        --g_unk_71726b21d4;
        fn_71002199d8(g_unk_7101d47300, self->second, 0);
        self->second = nullptr;
        if (self->first) {
            fn_71002199d8(g_unk_7101d47300, self->first, 0);
            self->first = nullptr;
        }
    }
}

void fn_710035d4ec(UnkRenderItemPair_b64a2* self) { ReleasePair(self); }
void fn_710035d558(UnkRenderItemPair_b64a2* self) { ReleasePair(self); }

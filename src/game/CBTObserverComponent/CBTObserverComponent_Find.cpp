// A search in the CBTObserverComponent unit: fn_7100ca7494 returns the first hit fn_7100ca2048 gives for
// `query` over the enabled (+0x14) observers in the array at +0x90 (count at +0xa0), or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableTileGroup.h"
#include "types.h"

struct UnkQueryObj;

struct UnkBTObserver_CBTObserverComponent_Find {
    u8 pad_0x0[0x14];
    bool enabled;
};

struct UnkBTObserverComponent {
    u8 pad_0x0[0x90];
    UnkBTObserver_CBTObserverComponent_Find** data;  // 0x90
    u8 pad_0x98[0x8];
    u32 count;  // 0xa0
};

UnkQueryObj* fn_7100ca7494(UnkBTObserverComponent* self, void* query) {
    for (UnkBTObserver_CBTObserverComponent_Find** it = self->data, **end = self->data + self->count; it != end; ++it) {
        if ((*it)->enabled) {
            if (UnkQueryObj* hit = fn_7100ca2048(*it, query, 0))
                return hit;
        }
    }
    return nullptr;
}

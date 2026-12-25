// CShotManager::CTunableShotManager's unit (tools/tu_map.py): resizing a base::global::CRntVector of 0x290-byte
// objects: a larger capacity moves each object over (fn_7100eddc68) and destroys the old one (its
// vf_0x0), then new objects are constructed (fn_7100ecbddc) up to the new count. The shape of
// fn_7100c77bcc (src/game/UnkUnit2177/UnkObj188Vector_b43.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkObj290_b43a3.h"
#include "types.h"

static_assert(sizeof(UnkObj290_b43a3) == 0x290, "UnkObj290_b43a3 layout");

void fn_7100ecbddc(UnkObj290_b43a3* self);  // constructor

void CShotManager_ResizeObj290Vector(base::global::CRntVector<UnkObj290_b43a3>* self, u32 n) {
    if (self->capacity < n) {
        UnkObj290_b43a3* p =
            static_cast<UnkObj290_b43a3*>(self->allocator->Allocate((u64)n * sizeof(UnkObj290_b43a3), 8, self->flags));
        if (UnkObj290_b43a3* old = self->data) {
            UnkObj290_b43a3* dst = p;
            for (u32 i = 0; i < self->count; ++i) {
                CShotManager_CopyConstructElement290(dst, old);
                old->vf_0x0();
                ++dst;
                ++old;
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = n;
    }
    for (u32 i = self->count; i < n; ++i)
        fn_7100ecbddc(&self->data[i]);
    self->count = n;
}

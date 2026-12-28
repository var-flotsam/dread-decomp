// Unit 2177 (tools/tu_map.py, no name hint): resizing a base::global::CRntVector of colliders held by value
// (game/logic/collision/UnkCollider188.h; the ones src/game/CCharClassEventScenarioComponent/fn_71007e44b8.cpp
// creates, constructed by fn_7100d36624): a larger capacity moves each collider over (fn_7100d36688) and
// destroys the old one (its vf_0x8), then new colliders are constructed up to the new count.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkCollider188.h"
#include "types.h"

// As src/game/CCharClassEventScenarioComponent/fn_71007e44b8.cpp declares it.
struct UnkObj_71007e44b8;

void fn_7100c77bcc(base::global::CRntVector<UnkCollider188>* self, u32 n) {
    if (self->capacity < n) {
        UnkCollider188* p =
            static_cast<UnkCollider188*>(self->allocator->Allocate((u64)n * sizeof(UnkCollider188), 8, self->flags));
        if (UnkCollider188* old = self->data) {
            UnkCollider188* dst = p;
            for (u32 i = 0; i < self->count; ++i) {
                fn_7100d36688(dst, old);
                old->Destroy();
                ++dst;
                ++old;
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = n;
    }
    for (u32 i = self->count; i < n; ++i)
        fn_7100d36624(reinterpret_cast<UnkObj_71007e44b8*>(&self->data[i]));
    self->count = n;
}

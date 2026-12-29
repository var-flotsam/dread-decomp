// Unit 2200 (CCutSceneDef neighbourhood): erases the 0xa0-byte entry an index iterator names from a
// vector: destroys it, moves each later entry down one and destroys the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkElement_7100c886c0.h"
#include "game/UnkTU2200.h"
#include "types.h"

static inline void EraseAt_lc8ea9c(base::global::CRntVector<UnkElement_7100c886c0>* self, u32 index) {
    if (index >= self->count)
        return;
    fn_7100c886c0(&self->data[index]);
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkElement_7100c886c0* src = &self->data[i] + 1;
        new (src - 1) UnkElement_7100c886c0(static_cast<UnkElement_7100c886c0&&>(*src));
        fn_7100c886c0(&self->data[i] + 1);
    }
    self->count = self->count - 1;
}

// The array as reflection passes it, of no known type.
struct UnkCutSceneArray_lc8ea9c;

void fn_7100c8ea9c(UnkCutSceneArray_lc8ea9c* array, const u32* it) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkElement_7100c886c0>*>(array);
    UnkElement_7100c886c0* base = reinterpret_cast<UnkElement_7100c886c0*>(array);
    u64 offset = (u64)*it * sizeof(UnkElement_7100c886c0);
    auto* p = reinterpret_cast<UnkElement_7100c886c0*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_lc8ea9c(self, (u32)(p - base));
}

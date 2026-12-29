// CFixedDynamicSmartLinkRule's unit: erases the value an element pointer names from the array in
// UnkNavRuleValues_A1_b75.h, moving later values down one, and returns the pointer to the value now at that position.
// The values move as the 0x50-byte entries CFixedDynamicSmartLinkRule_PushBack.cpp appends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkNavRuleValues_A1_b75.h"
#include "game/navmesh/CFixedDynamicSmartLinkRule.h"
#include "game/navmesh/UnkSmartLinkEntry.h"
#include "game/navmesh/UnkSmartLinkEntryArray.h"
#include "types.h"

// Destroys the entry at `index` and moves the later ones down.
static inline void EraseEntry(UnkSmartLinkEntryArray* self, u32 index) {
    fn_710026ead0(&self->data[index]);
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkSmartLinkEntry* src = &self->data[i] + 1;
        new (src - 1) UnkSmartLinkEntry(static_cast<UnkSmartLinkEntry&&>(*src));
        fn_710026ead0(&self->data[i] + 1);
    }
    self->count = self->count - 1;
}

UnkNavRuleValue_A1_b75* fn_7100273bb0(UnkNavRuleValues_A1_b75* self, UnkNavRuleValue_A1_b75* it) {
    u32 index = (u32)(it - self->data);
    if (index < self->count)
        EraseEntry(reinterpret_cast<UnkSmartLinkEntryArray*>(self), index);
    return &self->data[index];
}

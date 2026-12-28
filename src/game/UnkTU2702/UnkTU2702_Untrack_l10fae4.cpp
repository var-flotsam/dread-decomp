// Unit 2702 (CAIComponent): drops an object from the AI's list of tracked objects (the list at +0x14548), if
// it is in it, then forwards the AI's link at +0x30 to the list at +0x1928.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CInputComponent.h"
#include "types.h"

struct UnkAiTracked_l10fae4 {
    u8 pad_0x0[0x30];
    UnkWeakTarget* field_0x30;
    u8 pad_0x38[0x1928 - 0x38];
    u8 field_0x1928;
    u8 pad_0x1929[0x14548 - 0x1929];
    base::global::CRntVector<void*> tracked;
};
static_assert(__builtin_offsetof(UnkAiTracked_l10fae4, tracked) == 0x14548, "UnkAiTracked_l10fae4 layout");

// The first entry equal to `object`, or end() when it is not in the list.
static inline void** Find_l10fae4(base::global::CRntVector<void*>& list, void* object) {
    for (u32 i = 0; i < list.count; ++i) {
        if (list.data[i] == object)
            return &list.data[i];
    }
    return list.end();
}

// Removes the first entry equal to `object`, shifting the later ones down.
static inline void Remove_l10fae4(base::global::CRntVector<void*>& list, void* object) {
    for (u32 i = 0; i < list.count; ++i) {
        if (list.data[i] == object) {
            list.EraseAt(i);
            return;
        }
    }
}

void fn_710110fae4(void* self, void* object) {
    UnkAiTracked_l10fae4* ai = static_cast<UnkAiTracked_l10fae4*>(self);
    if (Find_l10fae4(ai->tracked, object) == ai->tracked.end())
        return;
    Remove_l10fae4(ai->tracked, object);
    UnkWeakTarget** link = &ai->field_0x30;
    fn_7100874460(&ai->field_0x1928, link);
}

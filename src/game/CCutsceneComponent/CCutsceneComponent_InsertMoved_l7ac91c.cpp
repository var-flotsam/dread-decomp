// CCutsceneComponent's unit: moves a 0x88-byte polymorphic entry into an array of them at an index, shifting the
// later entries up one place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertElement.h"
#include "game/CCutsceneComponent.h"
#include "types.h"

struct UnkCutsceneEntry_A5_b68 {
    virtual void vf_0x0();
    virtual ~UnkCutsceneEntry_A5_b68();
    u8 pad_0x8[0x80];
};

// The entry's move constructor is known as a function only.
static inline void ConstructElement(UnkCutsceneEntry_A5_b68* dst, UnkCutsceneEntry_A5_b68&& source) {
    fn_71007abba4(dst, &source);
}

using UnkCutsceneEntries_l7ac91c = base::global::CRntVector<UnkCutsceneEntry_A5_b68>;

// InsertElement's growth for these entries: steps past each old entry before its virtual destructor runs.
static inline void* MoveElementsToNewBlock(UnkCutsceneEntries_l7ac91c* v, u32 new_capacity) {
    void* block = v->allocator->Allocate((u64)new_capacity * sizeof(UnkCutsceneEntry_A5_b68), 8, v->flags);
    if (UnkCutsceneEntry_A5_b68* src = v->data) {
        UnkCutsceneEntry_A5_b68* dst = static_cast<UnkCutsceneEntry_A5_b68*>(block);
        for (u32 i = 0; i < v->count; ++i) {
            fn_71007abba4(dst, src);
            (src++)->~UnkCutsceneEntry_A5_b68();
            ++dst;
        }
        v->allocator->Free(v->data);
    }
    return block;
}

void fn_71007ac91c(UnkCutsceneEntries_l7ac91c* self, UnkCutsceneEntry_A5_b68&& value, u32 index) {
    base::global::InsertElement(self, static_cast<UnkCutsceneEntry_A5_b68&&>(value), index);
}

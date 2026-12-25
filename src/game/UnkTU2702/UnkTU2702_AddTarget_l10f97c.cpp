// Unit 2702 (CAIComponent): adds a target to the component's list unless it is there, then
// reports it to the list at +0x1928.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CInputComponent.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkTarget_l10f97c;

struct UnkAIComponent_l10f97c {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x1928 - 0x38];
    u8 list_0x1928[0x14548 - 0x1928];  // a list of owners (fn_7100874460)
    base::global::CRntVector<UnkTarget_l10f97c*> targets;  // 0x14548
};
static_assert(__builtin_offsetof(UnkAIComponent_l10f97c, targets) == 0x14548, "layout");

// The index of the target in the list, or the list's count when it is not there.
static inline UnkTarget_l10f97c* const* Find_l10f97c(const base::global::CRntVector<UnkTarget_l10f97c*>& v,
                                                     UnkTarget_l10f97c* target) {
    for (u32 i = 0; i < v.count; ++i) {
        if (v.data[i] == target)
            return &v.data[i];
    }
    return &v.data[v.count];
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710110f97c(void* emmy, void* block) {
    UnkAIComponent_l10f97c* self = static_cast<UnkAIComponent_l10f97c*>(emmy);
    UnkTarget_l10f97c* target = static_cast<UnkTarget_l10f97c*>(block);
    base::global::CRntVector<UnkTarget_l10f97c*>& targets = self->targets;
    if (Find_l10f97c(targets, target) != &targets.data[targets.count])
        return;
    targets.PushBack(target);
    fn_7100874460(self->list_0x1928, &self->owner);
}

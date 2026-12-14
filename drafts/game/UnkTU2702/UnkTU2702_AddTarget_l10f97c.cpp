// Unit 2702 (CAIComponent): adds a target to the component's list unless it is there, then
// reports it to the list at +0x1928. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CInputComponent.h"
#include "types.h"

struct UnkTarget_l10f97c;

struct UnkAIComponent_l10f97c {
    u8 pad_0x0[0x14548];
    base::global::CRntVector<UnkTarget_l10f97c*> targets;  // 0x14548
};

// The index of the target in the list, or the list's count when it is not there.
static inline UnkTarget_l10f97c* const* Find_l10f97c(const base::global::CRntVector<UnkTarget_l10f97c*>& v,
                                                     UnkTarget_l10f97c* target) {
    for (u32 i = 0; i < v.count; ++i) {
        if (v.data[i] == target)
            return &v.data[i];
    }
    return &v.data[v.count];
}

void fn_710110f97c(UnkAIComponent_l10f97c* self, UnkTarget_l10f97c* target) {
    base::global::CRntVector<UnkTarget_l10f97c*>& targets = self->targets;
    if (Find_l10f97c(targets, target) != &targets.data[targets.count])
        return;
    targets.PushBack(target);
    fn_7100874460(reinterpret_cast<char*>(self) + 0x1928,
                  reinterpret_cast<UnkWeakTarget**>(reinterpret_cast<char*>(self) + 0x30));
}

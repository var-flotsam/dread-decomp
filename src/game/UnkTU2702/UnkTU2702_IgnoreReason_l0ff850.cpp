// Unit 2702 (CAIComponent's neighbourhood): adds a string id to (or removes it from) an AI's small list
// of reasons to be ignored, recomputes the ignored flag (track, timed override, listed reasons) and
// notifies the AI when it changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassIgnoreAITrack.h"
#include "types.h"

using base::global::CStrId;

// A list of at most four string ids, kept in place in raw storage.
struct UnkIdList_l0ff850 {
    u32 count;
    u8 storage[4 * sizeof(CStrId)];  // 0x4

    CStrId* begin() { return reinterpret_cast<CStrId*>(storage); }
    CStrId* end() { return begin() + count; }
    void Resize(u32 n) { fn_71007e572c(reinterpret_cast<UnkScenarioIdList_ovb0097*>(this), n); }
};
static_assert(sizeof(UnkIdList_l0ff850) == 0x24, "UnkIdList_l0ff850 layout");

struct UnkIgnoreOwner_l0ff850 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkIgnoreAI_l0ff850;
struct UnkIgnoreAIVtbl_l0ff850 {
    void* pad_0x0[230];
    void (*vf_0x730)(UnkIgnoreAI_l0ff850* self);
};

struct UnkIgnoreAI_l0ff850 {
    UnkIgnoreAIVtbl_l0ff850* vtable;
    u8 pad_0x8[0x28];
    UnkIgnoreOwner_l0ff850* owner;  // 0x30
    u8 pad_0x38[0x11e9];
    bool ignored;  // 0x1221
    u8 pad_0x1222[2];
    UnkIdList_l0ff850 reasons;  // 0x1224
    bool forced;                // 0x1248
    u8 pad_0x1249[3];
    f32 forced_time;  // 0x124c

    // Recomputes the ignored flag and notifies the AI when it changed.
    void UpdateIgnored() {
        const bool was_ignored = ignored;
        ignored = false;
        UnkAnimationComponent* animation = owner->animation;
        ignored = animation && fn_710117b348(animation, CCharClassIgnoreAITrack::refl_GetClass());
        if (forced) {
            const bool expired = forced_time <= 0.0f;
            ignored = true;
            if (expired) {
                ignored = false;
                forced = false;
            }
        }
        if (reasons.count != 0)
            ignored = true;
        if (was_ignored != ignored)
            vtable->vf_0x730(this);
    }
};
static_assert(__builtin_offsetof(UnkIgnoreAI_l0ff850, forced_time) == 0x124c, "layout");

void fn_71010ff850(UnkIgnoreAI_l0ff850* self, bool ignore, const CStrId& reason) {
    UnkIdList_l0ff850& list = self->reasons;

    CStrId* end = list.end();
    CStrId* it = std::find_if(list.begin(), end, [&reason](const CStrId& id) { return id == reason; });
    if (ignore) {
        if (it == end) {
            new (end) CStrId(reason);
            ++list.count;
        }
    } else if (it != end) {
        CStrId* last = end - 1;
        if (last != it)
            it->ReleaseAndTake(*last);
        list.Resize(list.count - 1);
    }
    self->UpdateIgnored();
}

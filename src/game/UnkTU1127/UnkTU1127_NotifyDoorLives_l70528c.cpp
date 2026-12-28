// Unit 1127: for every object in a handle list that has a door life component, passes it the owner's key
// (fn_71008d0740, add = false); then releases all the handles and empties the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU1376.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkDoorLife_b44a2;

struct UnkLifeComp_l70528c {
    virtual const base::reflection::CType* vf_0x0();
};

struct UnkHandleTarget_l70528c {
    u8 pad_0x0[0x1b8];
    UnkLifeComp_l70528c* life;  // 0x1b8
};

struct UnkHandle_l70528c : UnkRefObject {
    UnkHandleTarget_l70528c* target;  // 0x10
};

struct UnkOwner_l70528c {
    u8 pad_0x0[0x30];
    base::global::CStrId key;  // 0x30
};

struct UnkDoorNotify_l70528c {
    UnkOwner_l70528c* owner;       // 0x0
    UnkHandle_l70528c** handles;   // 0x8
    u32 count;                     // 0x10
};

void fn_710070528c(UnkDoorNotify_l70528c* self) {
    for (UnkHandle_l70528c** it = self->handles, **end = it + self->count; it != end; ++it) {
        UnkHandle_l70528c* handle = *it;
        if (!handle)
            continue;
        UnkHandleTarget_l70528c* target = handle->target;
        if (!target)
            continue;
        UnkLifeComp_l70528c* life = target->life;
        if (!life)
            continue;
        if (fn_710009d50c(life->vf_0x0(), fn_71008cb078()))
            fn_71008d0740(reinterpret_cast<UnkDoorLife_b44a2*>(life), false, &self->owner->key);
    }
    for (u64 i = 0; i < self->count; ++i) {
        if (UnkHandle_l70528c* handle = self->handles[i]) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    self->count = 0;
}

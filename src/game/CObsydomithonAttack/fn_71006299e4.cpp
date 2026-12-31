// CObsydomithonAttack's unit (tools/tu_map.py unit 945): picks the id of the attack's animation from
// what the owner's character class (+0x220) is playing: one of the unit's ids while a known track
// plays, the stage's own id once the attack has a stage, or the empty id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

extern CStrId g_unk_71726f8de8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726f8df0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726f8e18 __attribute__((visibility("hidden")));

struct UnkObsydomithonAttack_l6299e4 {
    void* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    s32 stage;  // 0x50
};

static inline UnkActor* Actor(UnkActor* owner) {
    return owner;
}

const StrIdBase* fn_71006299e4(UnkObsydomithonAttack_l6299e4* self) {
    if (!self->owner->field_0x220 || !fn_7100d7c990(Actor(self->owner)) || !self->owner->field_0x1f0)
        return &g_empty_str_id;
    // The target is looked up once more; the original does not use it.
    fn_7100d7c990(Actor(self->owner));
    bool first =
        fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0x6596032ae6e891b5, false) ||
        fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xdeb7707676ca4f15, false);
    // Three ids in a row.
    const CStrId* ids = &g_unk_71726f8df0;
    bool other =
        fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), g_unk_71726f8de8.data->Key(),
                      false) ||
        fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), g_unk_71726f8e18.data->Key(),
                      false);
    bool no_stage = self->stage == 0;
    const StrIdBase* id = &g_empty_str_id;
    if (other)
        id = ids + 1;
    if (first)
        id = ids;
    if (!no_stage)
        id = ids + 2;
    return id;
}

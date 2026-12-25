// Unit 2661 (CCutscene::CTunableCutscene): sets the 3-float position at +0x4d0 when any component differs by more than 0.001,
// copies it into the target object and calls virtual slot 0xd0 on each listed entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2661.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTarget_l6bcfc {
    u8 pad_0x0[0x4a8];
    base::math::Vector3 pos;  // 0x4a8
};

struct UnkTargetRef_l6bcfc {
    u8 pad_0x0[0x10];
    UnkTarget_l6bcfc* target;  // 0x10
};

struct UnkListed_l6bcfc {
    void** vtable;
};

struct UnkEntry_l6bcfc {
    u8 pad_0x0[0x18];
    UnkListed_l6bcfc* listed;  // 0x18
    u8 pad_0x20[0x10];
};

struct UnkOwner_l6bcfc {
    u8 pad_0x0[0x150];
    UnkEntry_l6bcfc* entries;  // 0x150
    u32 count;                 // 0x158
    u8 pad_0x15c[0x4d0 - 0x15c];
    base::math::Vector3 pos;  // 0x4d0
    u8 pad_0x4dc[0x4f8 - 0x4dc];
    UnkTargetRef_l6bcfc* targetRef;  // 0x4f8
};

// Typed as include/game/UnkTU2661.h declares it.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710106bcfc(UnkCutsceneObject_cs* object, const UnkVec3_cs& value) {
    UnkOwner_l6bcfc* self = reinterpret_cast<UnkOwner_l6bcfc*>(object);
    const base::math::Vector3* pos = reinterpret_cast<const base::math::Vector3*>(&value);
    if (UNK_CHANGED(self->pos.x, pos->x) || UNK_CHANGED(self->pos.y, pos->y) || UNK_CHANGED(self->pos.z, pos->z)) {
        self->pos = *pos;
        self->targetRef->target->pos = self->pos;
        UnkEntry_l6bcfc* it = self->entries;
        UnkEntry_l6bcfc* end = it + self->count;
        for (; it != end; ++it)
            reinterpret_cast<void (*)(UnkListed_l6bcfc*, base::math::Vector3*, int)>(it->listed->vtable[0xd0 / 8])(it->listed, &self->pos, 1);
    }
}

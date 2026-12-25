// Unit 1444: while the track's progress is past an entry's start, switches off the broadphase entry
// that entry holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU1444.h"
#include "types.h"

struct UnkHeld_l973f30 {
    virtual void vf_0x0();
    virtual ~UnkHeld_l973f30();
    s32 ref_count;  // 0x8
    UnkEntry* entry;  // 0x10
};

struct UnkTimed_l973f30 {
    virtual ~UnkTimed_l973f30();
    UnkHeld_l973f30* held;  // 0x8
    f32 start;              // 0x10
    u32 pad_0x14;
};

struct UnkOwner_l973f30 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkUnit1444_l973f30 {
    void* vtable;
    u8 pad_0x8[0x28];
    UnkOwner_l973f30* owner;  // 0x30
    u8 pad_0x38[0x1d0];
    UnkTimed_l973f30* entries;  // 0x208
    u32 count;                  // 0x210
};
static_assert(__builtin_offsetof(UnkUnit1444_l973f30, entries) == 0x208, "layout");

static inline void Release(UnkHeld_l973f30* held) {
    if (--held->ref_count == 0)
        delete held;
}

void fn_7100973f30(UnkUnit1444_l973f30* self) {
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;
    f32 progress = fn_710117808c(animation, 0xf4061ff25a2163d6);
    if (!(progress > 0.0f))
        return;
    for (UnkTimed_l973f30 *it = self->entries, *end = it + self->count; it != end;) {
        UnkTimed_l973f30* e = it++;
        UnkHeld_l973f30* held = e->held;
        if (held)
            ++held->ref_count;
        if (!(progress > e->start)) {
            if (held)
                Release(held);
            return;
        }
        if (held) {
            if (held->entry)
                fn_7100d35a98(held->entry, false);
            Release(held);
        }
    }
}

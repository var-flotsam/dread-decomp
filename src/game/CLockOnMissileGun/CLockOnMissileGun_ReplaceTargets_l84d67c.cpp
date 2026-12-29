// CLockOnMissileGun unit: replaces the gun's list of up to five target records with the
// accepted records of an incoming list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "game/UnkLockOnTarget_84d67c.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

typedef base::UnkCountedArray<UnkLockOnTarget_84d67c, 5> UnkLockOnTargets_84d67c;

struct UnkLockOnGun_84d67c {
    u8 pad_0x0[0x1920];
    UnkLockOnTargets_84d67c targets;  // 0x1920
    u8 pad_0x199c;
};
static_assert(__builtin_offsetof(UnkLockOnGun_84d67c, pad_0x199c) == 0x199c, "locked");

u32 fn_7100ab9a1c(char* p0);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710084d67c(UnkLockOnGun_84d67c* self, UnkLockOnTargets_84d67c* in) {
    if (self->pad_0x199c)
        return;
    for (u64 i = 0; i < self->targets.count; i++)
        self->targets.begin()[i].~UnkLockOnTarget_84d67c();
    self->targets.count = 0;
    for (UnkLockOnTarget_84d67c& target : *in) {
        if (!(fn_7100ab9a1c(reinterpret_cast<char*>(&target)) & 1))
            continue;
        const u32 count = self->targets.count;
        if (count > 4)
            continue;
        UnkLockOnTarget_84d67c* added = new (&self->targets.begin()[count]) UnkLockOnTarget_84d67c;
        *added = target;
        ++self->targets.count;
    }
}

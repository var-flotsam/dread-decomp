// Unit 2573: whether the owner's hit list already holds a finished entry for `actor` and the collision
// record its billboard collision component gives for the object the source handle points at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkHeldHandle.h"
#include "game/UnkTU2523.h"
#include "game/WeaponHit.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkTU2573Actor {
    u8 pad_0x0[0x2a0];
    ReflectedObject* collision;  // 0x2a0
};

struct UnkTU2573Source {
    WeakHandle* handle;
};

struct UnkTU2573Owner {
    u8 pad_0x0[0xf8];
    WeaponHit* hits;  // 0xf8
    u32 hit_count;    // 0x100
};

static const s32 kNoPart = -0x7fffffff - 1;

// A counted reference to an actor's weak handle.
static inline UnkHeldHandle HeldHandleOf(UnkWeakTarget* target) {
    return UnkHeldHandle(target ? fn_7100d78378(target) : nullptr);
}

static inline bool HasFinishedHit(const UnkTU2573Owner* self, const UnkHeldHandle& ref, const s32& part) {
    for (WeaponHit* hit = self->hits; hit != self->hits + self->hit_count; ++hit) {
        UnkWeakTarget* a = hit->actor ? hit->actor->target : nullptr;
        UnkWeakTarget* r = ref.Get();
        if (r != a)
            continue;
        if (part == hit->part || part == (hit->part < 0 ? -hit->part : hit->part)) {
            if (hit->field_0xc == kNoPart)
                return true;
        }
    }
    return false;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100ecf1ec(UnkTU2573Owner* self, UnkTU2573Actor* actor, UnkTU2573Source* source) {
    UnkHeldHandle ref = HeldHandleOf(reinterpret_cast<UnkWeakTarget*>(actor));
    s32 part = kNoPart;
    ReflectedObject* collision;
    if (actor && (collision = actor->collision) && fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914())) {
        UnkWeakTarget* object = source->handle ? source->handle->target : nullptr;
        part = fn_710086427c(reinterpret_cast<UnkCollisionContainer*>(collision),
                             reinterpret_cast<const UnkCollisionObject*>(object));
    }
    return HasFinishedHit(self, ref, part);
}

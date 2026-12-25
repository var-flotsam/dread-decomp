// Unit 2573 (tools/tu_map.py): appends a hit on `actor` to the owner's hit list: a counted reference to its weak
// handle and the part it was hit on (the collision record index, or the lowest s32 when it has none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSamusGunComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkHitInfo.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

// The growth of an array of 0x18-byte entries that start with a counted reference, declared as its definition
// (the gun component's shots) has it.
struct UnkGunShot_ovb0070;

static const s32 kNoPart = -0x7fffffff - 1;

// The actor hit (an UnkActor; here its collision container at +0x2a0 is read as the reflected object it is).
struct UnkHitActor_lece654 {
    u8 pad_0x0[0x2a0];
    ReflectedObject* collision;  // 0x2a0
};

// How a hit starts out: the last two words of its entry, copied in as one value.
struct UnkHitState_lece654 {
    s32 field_0x0 = kNoPart;
    f32 field_0x4 = 3.40282347e+38f;
};

// One entry of the hit list (game/WeaponHit.h's layout), its actor held as a counted reference.
struct UnkHitEntry_lece654 {
    UnkRefPtr actor;
    s32 part;
    UnkHitState_lece654 state;

    UnkHitEntry_lece654(const UnkRefPtr& actor, s32 part, const UnkHitState_lece654& state)
        : actor(actor), part(part), state(state) {}
};
static_assert(sizeof(UnkHitEntry_lece654) == 0x18, "UnkHitEntry_lece654 layout");

struct UnkHitOwner_lece654 {
    u8 pad_0x0[0xf8];
    base::global::CRntVector<UnkHitEntry_lece654> hits;  // 0xf8

    // Appends a hit, built in place; grows the list like CRntVector::PushBackCopy (including its hang).
    void AddHit(const UnkRefPtr& actor, s32 part) {
        u32 n = hits.count;
        u32 new_capacity = hits.capacity;
        if (new_capacity <= n && hits.step != 0)
            new_capacity = hits.GrownCapacity(n);
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_710085c338(reinterpret_cast<base::global::CRntVector<UnkGunShot_ovb0070>*>(&hits), new_capacity);
        new (&hits.data[hits.count]) UnkHitEntry_lece654(actor, part, UnkHitState_lece654());
        ++hits.count;
    }
};

// Takes a counted reference to a weak handle.
static inline UnkRefPtr MakeRef(WeakHandle* handle) {
    UnkRefPtr ref;
    if (handle)
        ++handle->ref_count;
    ref.ptr = handle;
    return ref;
}

void fn_7100ece654(UnkHitOwner_lece654* self, UnkHitActor_lece654* actor, const UnkHitInfo* info) {
    if (!actor)
        return;
    UnkRefPtr ref = MakeRef(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
    s32 part = kNoPart;
    ReflectedObject* collision = actor->collision;
    if (collision && fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914())) {
        UnkWeakTarget* source = info->source ? info->source->target : nullptr;
        part = fn_710086427c(reinterpret_cast<UnkCollisionContainer*>(collision),
                             reinterpret_cast<const UnkCollisionObject*>(source));
    }
    self->AddHit(ref, part);
}

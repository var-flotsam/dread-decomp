// CWeaponMovement unit: appends a hit on `actor` to the hit list: a counted reference to its weak handle and
// the part it was hit on (the collision record index, or the result of fn_7100ac6ed0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CSamusGunComponent.h"
#include "game/CWeaponMovement.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkHitInfo.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkRefl_fn_710031cd8c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(void*);

// The growth of an array of 0x18-byte entries that start with a counted reference, declared as its definition
// (the gun component's shots) has it.
struct UnkGunShot_ovb0070;

static const s32 kNoPart = -0x7fffffff - 1;

// The actor hit (an UnkActor; here its collision container at +0x2a0 is read as the reflected object it is).
struct UnkHitActor_lac7bec {
    u8 pad_0x0[0x2a0];
    ReflectedObject* collision;  // 0x2a0
};

// How a hit starts out: the last two words of its entry, copied in as one value.
struct UnkHitState_lac7bec {
    s32 field_0x0 = kNoPart;
    f32 field_0x4 = 3.40282347e+38f;
};

// One entry of the hit list (game/WeaponHit.h), its actor held as a counted reference.
struct UnkHitEntry_lac7bec {
    UnkRefPtr actor;
    s32 part;
    UnkHitState_lac7bec state;

    UnkHitEntry_lac7bec(const UnkRefPtr& actor, s32 part, const UnkHitState_lac7bec& state)
        : actor(actor), part(part), state(state) {}
};
static_assert(sizeof(UnkHitEntry_lac7bec) == 0x18, "UnkHitEntry_lac7bec layout");

struct UnkWeaponMovement_lac7bec {
    u8 pad_0x0[0x450];
    base::global::CRntVector<UnkHitEntry_lac7bec> hits;  // 0x450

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
        new (&hits.data[hits.count]) UnkHitEntry_lac7bec(actor, part, UnkHitState_lac7bec());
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

void fn_7100ac7bec(UnkWeaponMovement_lac7bec* self, UnkHitActor_lac7bec* actor, const UnkHitInfo* info) {
    if (!actor)
        return;
    UnkRefPtr ref = MakeRef(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
    s32 part;
    ReflectedObject* collision = actor->collision;
    if (collision && fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914())) {
        UnkWeakTarget* source = info->source ? info->source->target : nullptr;
        part = fn_710086427c(reinterpret_cast<UnkCollisionContainer*>(collision),
                             reinterpret_cast<const UnkCollisionObject*>(source));
    } else if (base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(actor)) {
        part = fn_7100ac6ed0(reinterpret_cast<UnkActor*>(actor), info);
    } else {
        part = kNoPart;
    }
    self->AddHit(ref, part);
}

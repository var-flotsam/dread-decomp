// CWeaponMovement unit: whether the hit list already holds a finished entry for `actor` and the part
// it was hit on (the collision record index, or the result of fn_7100ac6ed0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CWeaponMovement.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkHeldHandle.h"
#include "game/UnkHitInfo.h"
#include "game/UnkTU2523.h"
#include "game/WeaponHit.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkRefl_fn_710031cd8c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(void*);

// The actor hit (an UnkActor; here its collision container at +0x2a0 is read as the reflected object it is).
struct UnkHitActor_lac79d8 {
    u8 pad_0x0[0x2a0];
    ReflectedObject* collision;  // 0x2a0
};

struct UnkWeaponMovement_lac79d8 {
    u8 pad_0x0[0x450];
    WeaponHit* hits;  // 0x450
    u32 hit_count;    // 0x458
};

static const s32 kNoPart = -0x7fffffff - 1;

bool fn_7100ac79d8(void* self_, void* actor_, void* info_) {
    auto* self = static_cast<UnkWeaponMovement_lac79d8*>(self_);
    auto* actor = static_cast<UnkHitActor_lac79d8*>(actor_);
    auto* info = static_cast<UnkHitInfo*>(info_);

    // A counted reference to an actor's weak handle.
    UnkHeldHandle ref(actor ? fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)) : nullptr);
    s32 part;
    ReflectedObject* collision;
    if (actor && (collision = actor->collision) && fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914())) {
        UnkWeakTarget* source = info->source ? info->source->target : nullptr;
        part = fn_710086427c(reinterpret_cast<UnkCollisionContainer*>(collision),
                             reinterpret_cast<const UnkCollisionObject*>(source));
    } else if (base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(actor)) {
        part = fn_7100ac6ed0(reinterpret_cast<UnkActor*>(actor), info);
    } else {
        part = kNoPart;
    }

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

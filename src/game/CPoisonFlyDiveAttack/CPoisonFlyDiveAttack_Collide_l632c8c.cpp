// The CPoisonFlyDiveAttack unit. fn_7100632c8c: in state 4, a hit whose normal does not face along the dive
// direction (+0x48) and that is not a CCollisionComponent fn_710063337c accepts sends the owner's
// sub-object a fixed hash and moves to state 5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CPoisonFlyDiveAttack.h"
#include "types.h"

struct UnkWeakTarget;
struct UnkThermalComponent_ovb0097;

struct UnkDiveVec_l632c8c {
    f32 x;
    f32 y;
    f32 z;
};

inline f32 Dot(const UnkDiveVec_l632c8c& a, const UnkDiveVec_l632c8c& b) {
    f32 x = a.x;
    f32 y = a.y;
    f32 z = a.z;
    return x * b.x + y * b.y + b.z * z;
}

struct UnkDiveCollider_l632c8c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x10];
    UnkWeakTarget* field_0x18;
};
static_assert(__builtin_offsetof(UnkDiveCollider_l632c8c, field_0x18) == 0x18, "layout");

struct UnkDiveHitSource_l632c8c {
    u8 pad_0x0[0x10];
    UnkDiveCollider_l632c8c* collider;
};

struct UnkDiveHitLink_l632c8c {
    u8 pad_0x0[0x10];
    UnkDiveHitSource_l632c8c* source;
};

struct UnkDiveHit_l632c8c {
    UnkDiveHitLink_l632c8c* link;
    u8 pad_0x8[0x24];
    UnkDiveVec_l632c8c normal;
};

struct UnkDiveOwner_l632c8c {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkPoisonFlyDive_l632c8c {
    u8 pad_0x0[0x8];
    UnkDiveOwner_l632c8c* owner;
    u8 pad_0x10[0x38];
    UnkDiveVec_l632c8c dir;
    u32 field_0x54;
};

void fn_7100632c8c(UnkPoisonFlyDive_l632c8c* self, UnkDiveHit_l632c8c* hit) {
    if (self->field_0x54 != 4)
        return;
    if (Dot(hit->normal, self->dir) > 0.0f)
        return;
    UnkDiveCollider_l632c8c* collider = hit->link->source->collider;
    if (collider && fn_710009d50c(collider->refl_GetDynamicClass(), fn_710085fc44()) && collider->field_0x18 &&
        fn_710063337c(collider->field_0x18))
        return;
    UnkSpitSend(self->owner->field_0x220, 0xd5db744c287d7b51, 0xf4061ff25a2163d6);
    fn_7100631c90(self);
    self->field_0x54 = 5;
    fn_7100631c90(self);
}

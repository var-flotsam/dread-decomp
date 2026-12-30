// CGoliathXBurstProjectionBombsAttack's unit: picks the name of the attack the owner's AI component is to use next
// (+0x1780). When this attack was used second to last, or the target stands ahead and +0x64 is set, or six times in
// ten, it is g_unk_71726e55c8; otherwise the one the attack's definition names. Returns 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkAttackList_7100585e38.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

extern __attribute__((visibility("hidden"))) CStrId g_unk_71726e55c8;

struct UnkAIComponent_l585e38 : ReflectedObject {
    u8 pad_0x8[0x1168];
    // 0x1170: the attacks used so far, the last one at its +0x8
    UnkAttackList_7100585e38 history;
    u8 pad_0x1188[0x5f8];
    CStrId next_attack;  // 0x1780
};
static_assert(__builtin_offsetof(UnkAIComponent_l585e38, next_attack) == 0x1780, "next_attack");

struct UnkBombsDef_l585e38 {
    u8 pad_0x0[0x38];
    CStrId next_attack;  // 0x38
};

struct UnkBombsAttack_l585e38 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkBombsDef_l585e38* def;  // 0x28
    u8 pad_0x30[0x34];
    bool front;  // 0x64
};

static inline f32 Random01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

// The actor's position (the translation of its transform).
static inline CVector3D Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// How far ahead of the attack's owner its target is.
static inline f32 TargetAhead(UnkBombsAttack_l585e38* self) {
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    CVector3D dir = {m.m[2], m.m[6], m.m[10]};
    UnkActor* target = fn_7100d7c990(self->owner);
    return base::math::Dot(dir, Pos(target) - Pos(self->owner));
}

f32 fn_7100585e38(UnkBombsAttack_l585e38* self) {
    ReflectedObject* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_71010f6b50()))
        return 0.0f;
    UnkAIComponent_l585e38* ai = static_cast<UnkAIComponent_l585e38*>(object);
    bool usedBefore = ai->history.count >= 2 && ai->history.At(1)->attack == self;
    if (!usedBefore && (TargetAhead(self) < 0.0f || !self->front) && Random01() <= 0.4f)
        ai->next_attack = self->def->next_attack;
    else
        ai->next_attack = g_unk_71726e55c8;
    return 0.0f;
}

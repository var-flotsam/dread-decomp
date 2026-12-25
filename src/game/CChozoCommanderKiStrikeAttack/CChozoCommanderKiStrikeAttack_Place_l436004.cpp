// CChozoCommanderKiStrikeAttack unit: places the target actor on the owner's root-track bone, then
// turns it a quarter turn to face away from the side the owner faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/CAnimationComponent.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/CChozoCommanderKiStrikeAttackLayout.h"
#include "game/UnkActor.h"
#include "game/UnkXformNode.h"
#include "types.h"

// What the actor's vtable slot 0x118 is told of its transform's change.
struct UnkXformChange_l436004 {
    u32 kind;
};

// The target actor as this function sees it.
struct UnkKiStrikeTarget_l436004 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x3b0 - 0x94];
    bool placed;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool turned;  // 0x3c0

    void Commit(u32 kind) {
        UnkXformChange_l436004 change;
        change.kind = kind;
        reinterpret_cast<void (*)(UnkKiStrikeTarget_l436004*, Transform*, UnkXformChange_l436004*)>(
            vtable[0x118 / 8])(this, &transform, &change);
    }

    // Transform::SetAngle written on the actor, then reported as an angle change.
    void Turn(const base::math::Vector3& v) {
        Transform* xf = &transform;
        if ((transform.flags & 0xc) == 8) {
            transform.scale = fn_7100076cec(xf);
            transform.flags |= 4;
        }
        transform.angle = v;
        transform.flags = (transform.flags & ~8u) | 2;
        UnkXformChange_l436004 change;
        change.kind = 2;
        reinterpret_cast<void (*)(UnkKiStrikeTarget_l436004*, Transform*, UnkXformChange_l436004*)>(
            vtable[0x118 / 8])(this, xf, &change);
    }
};
static_assert(__builtin_offsetof(UnkKiStrikeTarget_l436004, transform.flags) == 0x90, "layout");
static_assert(__builtin_offsetof(UnkKiStrikeTarget_l436004, turned) == 0x3c0, "layout");

inline UnkKiStrikeTarget_l436004* TargetOf_l436004(CChozoCommanderKiStrikeAttack* self) {
    return reinterpret_cast<UnkKiStrikeTarget_l436004*>(fn_7100d7c990(OwnerActor(self)));
}

inline const base::math::Matrix44& OwnerMatrix_l436004(CChozoCommanderKiStrikeAttack* self) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(OwnerActor(self)->field_0x38));
}

void fn_7100436004(CChozoCommanderKiStrikeAttack* self) {
    const u64 kRootTrack = 0xf4061ff25a2163d6ull;
    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(OwnerActor(self)->field_0x220);

    base::math::Matrix44 bone = {};
    bone.m[15] = 1.0f;
    bone.m[10] = 1.0f;
    bone.m[5] = 1.0f;
    bone.m[0] = 1.0f;

    UnkCutsceneTimeline* timeline = static_cast<UnkCutsceneTimeline*>(fn_7101177d2c(anim, kRootTrack));
    u64 key = GameManagerIdTable().field_0xd38.data->Key();
    fn_710117808c(anim, kRootTrack);
    if (!fn_7101179e68(anim, timeline, key, &bone, 2))
        return;

    base::math::CopyMatrix(&bone, fn_71000127c8(OwnerMatrix_l436004(self), bone));
    UnkKiStrikeTarget_l436004* target = TargetOf_l436004(self);
    target->transform.SetTranslation(base::math::Vector3(bone.m[3], bone.m[7], bone.m[11]));
    target->Commit(1);
    target->placed = true;

    f32 side = OwnerMatrix_l436004(self).m[2];
    target = TargetOf_l436004(self);
    target->Turn(base::math::Vector3(0.0f, side > 0.0f ? -1.5707964f : 1.5707964f, 0.0f));
    target->turned = true;
}

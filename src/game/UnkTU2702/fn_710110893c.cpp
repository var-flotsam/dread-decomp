// Unit 2702 (hint CAIComponent): a hit landed on the actor's target: plays the target's melee hit effect
// (kind 5) at the hit position, turned to the hit direction, and shows the owner's hit effect at that
// position in the owner's frame.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/Matrix44.h"
#include "base/UnkMatrix44Words.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CFXComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::CVector3D;

struct UnkMelee;

struct UnkSwitchObject;

struct UnkFxObjectVtable_l10893c {
    void* unk_0x0[2];
    void (*set_position)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x10
    void (*set_rotation)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x18
    void (*set_scale)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);     // 0x20
    void* unk_0x28[13];
    void (*set_loop)(UnkFxObject_ovb0041* self, bool loop);  // 0x90
    void (*set_speed)(UnkFxObject_ovb0041* self, f32 speed);  // 0x98
};
static inline UnkFxObjectVtable_l10893c* FxVtable(UnkFxObject_ovb0041* fx) {
    return *reinterpret_cast<UnkFxObjectVtable_l10893c**>(fx);
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

struct UnkHitTarget_l10893c {
    u8 pad_0x0[0x2f8];
    UnkMelee* melee;  // 0x2f8
};

struct UnkHitOwner_l10893c {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1ec];
    void* fx_object;  // 0x280
};
static_assert(__builtin_offsetof(UnkHitOwner_l10893c, fx_object) == 0x280, "layout");

struct UnkHitAI_l10893c {
    u8 pad_0x0[0x30];
    UnkHitOwner_l10893c* owner;  // 0x30
};

struct UnkHitMessage_l10893c {
    u8 pad_0x0[0x14];
    base::math::Vector3 position;   // 0x14
    base::math::Vector3 direction;  // 0x20
};

void fn_710110893c(UnkHitAI_l10893c* self, void* sender, const UnkHitMessage_l10893c* hit) {
    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    if (!target)
        return;
    UnkMelee* melee = reinterpret_cast<UnkHitTarget_l10893c*>(target)->melee;
    if (!melee)
        return;

    f32 dx = hit->direction.x;
    f32 dy = hit->direction.y;
    f32 dz = hit->direction.z;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    base::math::Vector3 position = hit->position;
    f32 nx = dx * inv;
    f32 ny = dy * inv;
    base::math::Vector3 angles(0.0f, -1.5707964f, atan2f(ny, nx));

    UnkModelManager* manager = ModelManager();
    const CFilePathStrId& path = fn_710092f204(melee, 5);
    base::math::Vector3 at = position;
    base::math::Vector3 rotation = angles;
    base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &path, false, true);
    if (fx) {
        FxVtable(fx)->set_position(fx, &at);
        FxVtable(fx)->set_rotation(fx, &rotation);
        FxVtable(fx)->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        FxVtable(fx)->set_loop(fx, false);
        FxVtable(fx)->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }

    UnkHitOwner_l10893c* owner = self->owner;
    base::math::Vector3 local = position - owner->transform.GetTranslation();
    UnkMatrix44Words inverse =
        CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&owner->transform.GetMatrix()));
    fn_710007839c(reinterpret_cast<base::math::Matrix44*>(&inverse));
    base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&inverse), &local);
    local = moved;
    void* object = self->owner->fx_object;
    base::math::Vector3 offset = moved;
    base::math::Vector3 turn = angles;
    fn_710115217c(object, fx, 0, 4, &g_empty_str_id, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(turn), nullptr);
}

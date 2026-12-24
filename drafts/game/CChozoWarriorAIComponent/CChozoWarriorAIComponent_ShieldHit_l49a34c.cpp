// CChozoWarriorAIComponent unit: a hit while the shield is up shows the target's melee hit effect at the hit
// point, turned to the hit normal, and shows "Shield_SKN" on the owner at that point in the owner's frame;
// otherwise the base handles the hit. Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/UnkMatrix44Words.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CFXComponent.h"
#include "game/CMeleeComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::CVector3D;

struct UnkMelee;
struct UnkSwitchObject;
void fn_710007b8f0(char** self, const char* str);
void fn_710007b9d8(char** self);

extern char g_unk_71016499f0[];

static inline UnkFxObjectVtable_ovb0041* FxVtable(UnkFxObject_ovb0041* fx) {
    return *reinterpret_cast<UnkFxObjectVtable_ovb0041**>(fx);
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline const CVector3D& AsCVector(const base::math::Vector3& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

static inline base::math::Vector3 Copy(const base::math::Vector3& v) {
    return v;
}

// A heap copy of a C string, freed at the end of its scope.
struct UnkHeapName_l49a34c {
    char* text;

    UnkHeapName_l49a34c(const char* str) : text(nullptr) { fn_710007b8f0(&text, str); }
    ~UnkHeapName_l49a34c() { fn_710007b9d8(&text); }
};

struct UnkChozoWarriorTarget_l49a34c {
    u8 pad_0x0[0x2f8];
    UnkMelee* melee;  // 0x2f8
};

struct UnkChozoWarriorHit_l49a34c {
    u8 pad_0x0[0x14];
    base::math::Vector3 position;  // 0x14
    base::math::Vector3 normal;    // 0x20
};

struct UnkChozoWarriorAI_l49a34c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14999 - 0x38];
    bool shield_up;  // 0x14999
};

void fn_710110893c(UnkChozoWarriorAI_l49a34c* self, void* sender, UnkChozoWarriorHit_l49a34c* hit);

void fn_710049a34c(UnkChozoWarriorAI_l49a34c* self, void* sender, UnkChozoWarriorHit_l49a34c* hit) {
    if (!self->shield_up) {
        fn_710110893c(self, sender, hit);
        return;
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkMelee* melee = reinterpret_cast<UnkChozoWarriorTarget_l49a34c*>(target)->melee;
    if (!melee)
        return;

    f32 dx = hit->normal.x;
    f32 dy = hit->normal.y;
    f32 dz = hit->normal.z;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    base::math::Vector3 point = hit->position;
    f32 nx = dx * inv;
    f32 ny = dy * inv;
    f32 angle = atan2f(ny, nx);

    base::math::Vector3 turn(0.0f, -1.5707964f, angle);

    UnkModelManager* manager = ModelManager();
    const CFilePathStrId& path = fn_710092f204(melee, 5);
    base::math::Vector3 position = point;
    base::math::Vector3 rotation(0.0f, -1.5707964f, angle);
    base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &path, false, true);
    if (fx) {
        FxVtable(fx)->set_position(fx, &position);
        FxVtable(fx)->set_rotation(fx, &rotation);
        FxVtable(fx)->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        FxVtable(fx)->set_loop(fx, false);
        FxVtable(fx)->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }

    // The hit point in the owner's frame: relative to the shield joint when the owner has one.
    UnkActor* owner = self->owner;
    f32 origin_x = owner->field_0x44;
    f32 origin_y = owner->field_0x54;
    f32 origin_z = owner->field_0x64;
    base::math::Matrix44 joint;
    for (u32 i = 0; i < 16; ++i)
        joint.m[i] = 0.0f;
    joint.m[15] = 1.0f;
    joint.m[10] = 1.0f;
    joint.m[5] = 1.0f;
    joint.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(owner->field_0x228), g_unk_71016499f0, &joint, 0)) {
        origin_x = joint.m[3];
        origin_y = joint.m[7];
        origin_z = joint.m[11];
    }
    base::math::Vector3 local(point.x - origin_x, point.y - origin_y, point.z - origin_z);
    UnkMatrix44Words frame = CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&joint));
    fn_710007839c(reinterpret_cast<base::math::Matrix44*>(&frame));
    local = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&frame), &local);

    fn_710115217c(self->owner->field_0x280, fx, 0, 6, &g_empty_str_id, AsCVector(base::math::Vector3(local)),
                  AsCVector(Copy(turn)),
                  UnkHeapName_l49a34c("Shield_SKN").text);
}

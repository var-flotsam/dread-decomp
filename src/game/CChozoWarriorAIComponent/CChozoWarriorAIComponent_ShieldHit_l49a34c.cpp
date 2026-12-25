// CChozoWarriorAIComponent unit: a hit while the shield is up plays the target's melee hit effect at the hit
// position, turned to the hit direction, and links it to the shield part of the owner's model; any other hit
// goes to the base's handler.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMelee;
struct UnkSwitchObject;
struct UnkHitAI_l10893c;
struct UnkHitMessage_l10893c;
void fn_710007b8f0(char** self, const char* str);
void fn_710007b9d8(char* p0);
void fn_710110893c(UnkHitAI_l10893c* self, void* sender, const UnkHitMessage_l10893c* hit);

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

// Links an effect to a part of the owner's model, placed and turned in the owner's frame.
static inline void LinkEffect(void* object, UnkFxObject_ovb0041* fx, Vector3 offset, Vector3 turn, char* part) {
    fn_710115217c(object, fx, 0, 6, &g_empty_str_id, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(turn), part);
}

// A heap copy of a C string, freed at the end of its scope.
struct UnkHeapName_l49a34c {
    char* text;

    UnkHeapName_l49a34c(const char* str) : text(nullptr) { fn_710007b8f0(&text, str); }
    ~UnkHeapName_l49a34c() { fn_710007b9d8(reinterpret_cast<char*>(&text)); }
};

struct UnkHitTarget_l49a34c {
    u8 pad_0x0[0x2f8];
    UnkMelee* melee;  // 0x2f8
};

struct UnkHitOwner_l49a34c {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* model;  // 0x228
    u8 pad_0x230[0x280 - 0x230];
    void* fx_object;  // 0x280
};
static_assert(__builtin_offsetof(UnkHitOwner_l49a34c, fx_object) == 0x280, "layout");

struct UnkHitMessage_l49a34c {
    u8 pad_0x0[0x14];
    Vector3 position;   // 0x14
    Vector3 direction;  // 0x20
};

struct UnkChozoWarriorAI_l49a34c {
    u8 pad_0x0[0x30];
    UnkHitOwner_l49a34c* owner;  // 0x30
    u8 pad_0x38[0x14999 - 0x38];
    bool shield_up;  // 0x14999
};

void fn_710049a34c(UnkChozoWarriorAI_l49a34c* self, void* sender, const UnkHitMessage_l49a34c* hit) {
    if (!self->shield_up) {
        fn_710110893c(reinterpret_cast<UnkHitAI_l10893c*>(self), sender,
                      reinterpret_cast<const UnkHitMessage_l10893c*>(hit));
        return;
    }
    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    UnkMelee* melee = reinterpret_cast<UnkHitTarget_l49a34c*>(target)->melee;
    if (!melee)
        return;

    f32 dx = hit->direction.x;
    f32 dy = hit->direction.y;
    f32 dz = hit->direction.z;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    Vector3 position = hit->position;
    f32 nx = dx * inv;
    f32 ny = dy * inv;
    Vector3 angles(0.0f, -1.5707964f, atan2f(ny, nx));

    UnkModelManager* manager = ModelManager();
    const CFilePathStrId& path = fn_710092f204(melee, 5);
    Vector3 at = position;
    Vector3 rotation = angles;
    Vector3 scale(1.0f, 1.0f, 1.0f);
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

    // The hit position in the frame of the shield's joint, taken from the owner's position without one.
    Vector3 origin = self->owner->transform.GetTranslation();
    base::math::Matrix44 joint;
    for (u32 i = 0; i < 16; ++i)
        joint.m[i] = 0.0f;
    joint.m[15] = 1.0f;
    joint.m[10] = 1.0f;
    joint.m[5] = 1.0f;
    joint.m[0] = 1.0f;
    if (fn_71011735e8(self->owner->model, g_unk_71016499f0, &joint, 0))
        origin = Vector3(joint.m[3], joint.m[7], joint.m[11]);
    Vector3 local = position - origin;
    UnkMatrix44Words inverse = CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&joint));
    fn_710007839c(reinterpret_cast<base::math::Matrix44*>(&inverse));
    local = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&inverse), &local);
    LinkEffect(self->owner->fx_object, fx, local, angles, UnkHeapName_l49a34c("Shield_SKN").text);
}

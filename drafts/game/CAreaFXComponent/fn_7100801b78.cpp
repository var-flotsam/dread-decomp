// CAreaFXComponent unit (tools/tu_map.py unit 1263): ends the area effect. Unregisters its ids from the owner's
// collision container, plays the end key on the linked actor, turns a side or char-class enemy owner to face along
// its movement and hands it a kind-5 parameter block, then releases the colliders. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCollisionComponent.h"
#include "game/CMovementComponent.h"
#include "game/CSceneComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkRefl_fn_71007fe6b8;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71007fe6b8>(void*);
void fn_710088c1b8(char* self);

struct UnkAreaFXColl_ovb0081;
void CAreaFXComponent_ReleaseColliderList(UnkAreaFXColl_ovb0081* self);
char* fn_71007fae70(char* p0);

// The effect ids: one at +0x20, the numbered ones from +0x30.
struct UnkAreaFXIds_l801b78 {
    u8 pad_0x0[0x20];
    CStrId field_0x20;
    u8 pad_0x28[0x8];
    CStrId field_0x30[8];
};
__attribute__((visibility("hidden"))) extern UnkAreaFXIds_l801b78 g_unk_7172721508;

extern u64 g_unk_710164abe0;
extern u64 g_unk_710164abe8;

// The owner's movement as fn_71010d0e38 takes it.
struct UnkMovement_71010d0e38 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* field_0x10;
    u8 pad_0x18[0x70 - 0x18];
    f32 field_0x70;
};
static_assert(__builtin_offsetof(UnkMovement_71010d0e38, field_0x70) == 0x70, "");

struct UnkAreaFXCharClass_l801b78 : ReflectedObject {
    u8 pad_0x8[0x174 - 0x8];
    f32 field_0x174;
    f32 field_0x178;
    f32 field_0x17c;
    f32 field_0x180;
};
static_assert(__builtin_offsetof(UnkAreaFXCharClass_l801b78, field_0x174) == 0x174, "");

struct UnkAreaFXAI_l801b78 {
    u8 pad_0x0[0x16e6];
    bool field_0x16e6;
};

struct UnkAreaFXState_l801b78 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};

struct UnkAreaFXOwner_l801b78 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkAreaFXState_l801b78* field_0x1b8;
    u8 pad_0x1c0[0x218 - 0x1c0];
    UnkMovement_71010d0e38* field_0x218;
    u8 pad_0x220[0x8];
    void* field_0x228;
    u8 pad_0x230[0x10];
    UnkAreaFXAI_l801b78* field_0x240;
    u8 pad_0x248[0x298 - 0x248];
    void* field_0x298;
    UnkCollisionContainer* field_0x2a0;

    void SetAngles(const base::math::CVector3D* angles, bool flag) {
        reinterpret_cast<void (*)(UnkAreaFXOwner_l801b78*, const base::math::CVector3D*, bool)>(vtable[0xd8 / 8])(this, angles,
                                                                                                   flag);
    }
};
static_assert(__builtin_offsetof(UnkAreaFXOwner_l801b78, field_0x1b8) == 0x1b8, "");
static_assert(__builtin_offsetof(UnkAreaFXOwner_l801b78, field_0x240) == 0x240, "");
static_assert(__builtin_offsetof(UnkAreaFXOwner_l801b78, field_0x2a0) == 0x2a0, "");

// A counted link to the actor that plays the end key.
struct UnkAreaFXLink_l801b78 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
    UnkActor* actor;  // 0x10
};

struct UnkAreaFXComponent_l801b78 {
    u8 pad_0x0[0x30];
    UnkAreaFXOwner_l801b78* owner;  // 0x30
    u8 pad_0x38[0x8];
    f32 field_0x40;
    u8 pad_0x44[0x3b0 - 0x44];
    UnkAreaFXLink_l801b78* link;  // 0x3b0
    u8 pad_0x3b8[0x3c4 - 0x3b8];
    s32 id_count;  // 0x3c4
    bool field_0x3c8;
    u8 pad_0x3c9[0x7];
    u8 field_0x3d0[0x10];

    void ApplyAngles(const base::math::CVector3D& angles) {
        if (owner->field_0x240)
            owner->field_0x240->field_0x16e6 = true;
        owner->SetAngles(&angles, true);
    }
};
static_assert(__builtin_offsetof(UnkAreaFXComponent_l801b78, id_count) == 0x3c4, "");
static_assert(__builtin_offsetof(UnkAreaFXComponent_l801b78, field_0x3d0) == 0x3d0, "");

// The kind-5 parameter block with the direction to face.
struct UnkAreaFXParams_l801b78 {
    void** vtable;
    base::math::CVector3D dir;  // 0x8
    bool field_0x14;
    u32 field_0x18;
    bool field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 field_0x34;
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkAreaFXParams_l801b78, field_0x34) == 0x34, "");

template <const CClass* (*GetClass)()>
inline ReflectedObject* CastTo(ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), GetClass()) ? obj : nullptr;
}

void fn_7100801b78(UnkAreaFXComponent_l801b78* self, bool flag) {
    UnkCollisionContainer* collision = self->owner->field_0x2a0;
    while (--self->id_count >= 0)
        fn_7100863a8c(collision, &g_unk_7172721508.field_0x30[self->id_count]);
    fn_7100863a8c(collision, &g_unk_7172721508.field_0x20);
    self->id_count = 0;
    if (self->field_0x3c8) {
        self->field_0x3c8 = false;
        fn_71008659c4(collision, 0x10000, 0x10, self->field_0x3d0);
    }

    if (self->link && self->link->actor) {
        if (self->field_0x40 > 0.0f && self->owner->field_0x1b8->field_0x70 != 2)
            fn_7100d7c828(self->link->actor, &g_unk_710164abe0, false);
        else
            fn_7100d7c828(self->link->actor, &g_unk_710164abe8, false);
        if (UnkAreaFXLink_l801b78* link = self->link) {
            if (--link->ref_count == 0)
                link->vf_0x10();
            self->link = nullptr;
        }
    }

    if (ReflectedObject* life = base::reflection::refl_FindTyped<UnkRefl_fn_71007fe6b8>(self->owner))
        fn_710088c1b8(reinterpret_cast<char*>(life));
    else if (self->owner->field_0x228)
        fn_71009f19b0(self->owner->field_0x228, true);

    UnkMovement_71010d0e38* movement = self->owner ? self->owner->field_0x218 : nullptr;
    ReflectedObject* side = movement ? CastTo<fn_71009b57c4>(movement) : nullptr;
    UnkAreaFXCharClass_l801b78* charClass =
        movement && movement->field_0x10
            ? static_cast<UnkAreaFXCharClass_l801b78*>(CastTo<fn_710095629c>(movement->field_0x10))
            : nullptr;
    void* target = self->owner ? self->owner->field_0x298 : nullptr;
    if (movement && target && fn_71010d0e38(movement) && charClass) {
        f32 dir = movement->field_0x70 >= 0.0f ? 1.0f : -1.0f;
        base::math::CVector3D facing;
        if (side) {
            f32 sign = (f32)((dir > 0.0f) - (dir < 0.0f));
            f32 roll = charClass->field_0x180 - charClass->field_0x17c * sign;
            f32 yaw = charClass->field_0x178 - 1.5707963267948966 + charClass->field_0x174 * sign;
            facing.z = cosf(yaw);
            facing.x = sinf(yaw);
            facing.y = 0.0f;
            base::math::CVector3D angles(0.0f, yaw, roll);
            self->ApplyAngles(angles);
        } else {
            base::math::CVector3D up(0.0f, 1.0f, 0.0f);
            base::math::CVector3D forward(dir, 0.0f, 0.0f);
            self->owner->xform.GetMatrix();
            base::math::CVector3D right = -Cross(forward, up);
            base::math::Matrix44 m;
            {
                base::math::CVector3D pos = self->owner->xform.GetTranslation();
                fn_71000769f0(&m, &right, &up, &forward, &pos);
            }
            base::math::CVector3D angles = fn_7100076acc(reinterpret_cast<const Transform*>(&m));
            self->ApplyAngles(angles);
            facing.x = dir;
            facing.y = 0.0f;
            facing.z = 0.0f;
        }
        UnkAreaFXParams_l801b78 params;
        params.field_0x30 = false;
        params.field_0x20 = 0;
        params.field_0x28 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x34 = 5;
        params.field_0x39 = false;
        params.field_0x3b = false;
        params.field_0x3d = false;
        params.field_0x18 = 0;
        params.dir = facing;
        params.field_0x1c = true;
        params.field_0x14 = true;
        fn_71006f4b0c(target, &params, 1);
    }

    CAreaFXComponent_ReleaseColliderList(reinterpret_cast<UnkAreaFXColl_ovb0081*>(self));
    fn_71007fae70(reinterpret_cast<char*>(self));
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "base/reflection/CClass.h"
#include "game/logic/collision/UnkBvhTree.h"

struct UnkPoisonFlyDive_ovb0133;

// The class data (fn_7100630148's class) as this function reads it.
struct UnkDiveClass_71006314b4 {
    u8 pad_0x0[0xec];
    f32 field_0xec;  // 0xec
};

struct UnkDiveView_71006314b4 {
    u8 pad_0x0[0x8];
    UnkActor* field_0x8;  // 0x8
    u8 pad_0x10[0x10];
    base::reflection::ReflectedObject* field_0x20;  // 0x20
    u8 pad_0x28[0x8];
    base::math::CVector3D field_0x30;  // 0x30
    base::math::CVector3D field_0x3c;  // 0x3c
    base::math::CVector3D field_0x48;  // 0x48
    u8 pad_0x54[0xc];
    base::math::CVector3D field_0x60;  // 0x60
};

static inline f32 SignOf(f32 v) {
    return static_cast<f32>((0.0f < v) - (v < 0.0f));
}

static inline base::math::CVector3D ActorPosition(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline base::math::CVector3D Sub(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline base::math::CVector3D Add(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline base::math::CVector3D Scale(const base::math::CVector3D& v, f32 s) {
    return {v.x * s, v.y * s, v.z * s};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006314b4(UnkPoisonFlyDive_ovb0133* self) {
    UnkDiveView_71006314b4* dive = reinterpret_cast<UnkDiveView_71006314b4*>(self);
    if (!fn_7100d7c990(dive->field_0x8))
        return;
    UnkActor* other = fn_7100d7c990(dive->field_0x8);
    base::math::CVector3D d = Sub(ActorPosition(other), ActorPosition(dive->field_0x8));
    // The x only follows the target while it stays on the side the attack started on.
    if (SignOf(d.x) != SignOf(dive->field_0x60.x))
        d.x = dive->field_0x48.x;
    dive->field_0x48 = d;
    f32 inv = 1.0f / (__builtin_sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) + 0.0001f);
    dive->field_0x48.x *= inv;
    dive->field_0x48.y *= inv;
    dive->field_0x48.z *= inv;
    base::reflection::ReflectedObject* obj = dive->field_0x20;
    UnkDiveClass_71006314b4* cls = fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100630148())
                                       ? reinterpret_cast<UnkDiveClass_71006314b4*>(obj)
                                       : nullptr;
    base::math::CVector3D offset = Scale(dive->field_0x48, cls->field_0xec - dive->field_0x8->field_0x37c);
    base::math::CVector2D flat;
    fn_710007b430(&flat, &offset);
    base::math::CVector3D flat3 = {flat.x, flat.y, 0.0f};
    dive->field_0x3c = Add(flat3, dive->field_0x30);
}

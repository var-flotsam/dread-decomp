// build-flags: debug-info
// CQuetzoaXMultiTargetAttack's unit (tools/tu_map.py unit 960): launches one multi-target projectile,
// aimed from the launch node towards the target with a spread angle that alternates sides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkActorDefFactory;
struct UnkEntity;
struct UnkPowerUpLifeEntry_b52;
struct UnkPowerUpLifeType_b52;

extern char g_unk_710164a390[];                                          // the launch node's key
__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a398[];  // the basis' extra argument
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726fa878;      // the projectile's definition

void* fn_710063df28(void* owner);  // refl_FindTyped of "MOVEMENT".

struct UnkActorDefName_l63d920 {
    u8 pad_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

struct alignas(8) UnkActorDefType_l63d920 {
    u32 id;
};

// The projectile's class: its spread angle in degrees.
struct UnkProjectileClass_l63d920 : ReflectedObject {
    u8 pad_0x8[0x138];
    f32 spread;  // 0x140
};

struct UnkProjectileMovement_l63d920 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x28];
    base::math::Vector3 direction;  // 0x40
    u8 pad_0x4c[0x598];
    base::math::Vector3 target;  // 0x5e4

    void vf_0x290(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkProjectileMovement_l63d920*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkProjectileMovement_l63d920*)>(vtable[0x2c0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkProjectileMovement_l63d920, target) == 0x5e4, "layout");

struct UnkQuetzoaXMultiTargetAttack_l63d920 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x2c];
    f32 side;  // 0x3c: the spread's sign, flipped on every launch
};

// vtable slot 0xd0: sets the actor's position.
inline void SetPosition_l63d920(UnkActor* actor, const base::math::Vector3& position, bool flag) {
    reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd0 / 8])(actor, &position, flag);
}

// vtable slot 0xd8: sets the actor's rotation angles.
inline void SetAngles_l63d920(UnkActor* actor, const base::math::Vector3& angles, bool flag) {
    reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, &angles, flag);
}

inline f32 SignOf_l63d920(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

inline f32 DegToRad_l63d920(f32 deg) {
    return deg * 3.141592653589793 / 180.0;
}

// Normalises a vector in place.
inline void Normalize_l63d920(base::math::Vector3& v) {
    const f32 inv = InvLengthEps(v);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

void fn_710063d920(UnkQuetzoaXMultiTargetAttack_l63d920* self) {
    UnkActor* owner = self->owner;
    base::math::Vector3 origin(owner->field_0x44, owner->field_0x54, 0.0f);
    base::math::Matrix44 node = {};
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(owner->field_0x228), g_unk_710164a390, &node, 0)) {
        const base::math::Vector3 offset(0.0f, 0.0f, 0.0f);
        origin = base::math::Vector3(node.m[3], node.m[7], 0.0f) + offset;
    }

    UnkActor* target = fn_7100d7c990(self->owner);
    base::math::Vector3 target_pos;
    target_pos = reinterpret_cast<const Transform*>(target->field_0x38)->GetTranslation();
    base::math::Vector3 dir = target_pos - origin;
    const base::math::Matrix44& facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    if (SignOf_l63d920(facing.m[2]) != SignOf_l63d920(dir.x)) {
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        dir = base::math::Vector3(m.m[2], m.m[6], m.m[10]);
    }
    dir.z = 0.0f;

    UnkActorDefType_l63d920 type;
    UnkActorDefFactory* factory = g_unk_71726a0220;
    ++reinterpret_cast<UnkActorDefName_l63d920*>(g_unk_71726fa878.data)->use_count;
    const char* text = reinterpret_cast<UnkActorDefName_l63d920*>(g_unk_71726fa878.data)->text;
    type.id = g_unk_7172a0ba48;
    UnkActor* projectile = reinterpret_cast<UnkActor*>(fn_710119438c(
        factory, text, &g_unk_71726fa878, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
    if (!projectile)
        return;
    UnkProjectileMovement_l63d920* movement =
        static_cast<UnkProjectileMovement_l63d920*>(fn_710063df28(projectile));
    if (!movement)
        return;

    ReflectedObject* char_class = movement->char_class;
    UnkProjectileClass_l63d920* cls =
        fn_710009d50c(char_class->refl_GetDynamicClass(), fn_7100640b04()) ? static_cast<UnkProjectileClass_l63d920*>(char_class)
                                                              : nullptr;
    f32 spread = DegToRad_l63d920(cls->spread);
    base::math::Vector3 aim = RotateVec3AboutZ(dir, self->side * spread);
    Normalize_l63d920(aim);
    self->side = -self->side;

    SetPosition_l63d920(projectile, origin + aim * 50.0f, true);

    base::math::Vector3 right = Cross(base::math::Vector3(0.0f, 1.0f, 0.0f), aim);
    Normalize_l63d920(right);
    base::math::Vector3 up = Cross(aim, right);
    Normalize_l63d920(up);
    base::math::Matrix44 basis;
    fn_71000769f0(&basis, &right, &up, &aim, g_unk_710164a398);
    SetAngles_l63d920(projectile, fn_7100076acc(reinterpret_cast<const Transform*>(&basis)), true);

    movement->direction = aim;
    movement->vf_0x290(self->owner);
    movement->target = target_pos;
    movement->vf_0x2c0();
}

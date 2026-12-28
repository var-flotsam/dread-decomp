// CChozoCommanderEnergyShardsAttack's unit (tools/tu_map.py unit 647): launches the sphere that
// lets the shards go. With a sphere already out it is let go and the attack moves on; otherwise the sphere is spawned
// and held through a weak handle, placed at the owner (or at the owner's launch point) facing the middle
// of the commander's range, and its movement is aimed there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkMatrix44Words.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkRefl_fn_710042b0bc;
template <>
ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_710042b0bc>(void*);  // an actor's movement

// The sphere's definition and the launch point's key.
extern CStrId g_unk_71726c7590 __attribute__((visibility("hidden")));
extern char g_unk_7101649450[];

struct UnkEntity;

// The movement component of the sphere.
struct UnkSphereMovement_l42ac8c {
    void** vtable;
    u8 pad_0x8[0x38];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x58c];
    f32 target_x;  // 0x5d8
    f32 target_y;  // 0x5dc
    f32 target_z;  // 0x5e0

    void SetOwner(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkSphereMovement_l42ac8c*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    void Release() { reinterpret_cast<void (*)(UnkSphereMovement_l42ac8c*)>(vtable[0x2c0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkSphereMovement_l42ac8c, target_x) == 0x5d8, "layout");

struct UnkShardsTuning_l42ac8c {
    u8 pad_0x0[0x100];
    f32 height;  // 0x100
};

struct UnkShardsAttack_l42ac8c {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkShardsTuning_l42ac8c* tuning;  // 0x50
    WeakHandle* sphere;               // 0x58: the spawned sphere

    UnkActor* Sphere() const { return sphere ? reinterpret_cast<UnkActor*>(sphere->target) : nullptr; }
};

// The spawn's type argument.
struct UnkSphereDefType_l42ac8c {
    u32 id;
};

static inline UnkSphereMovement_l42ac8c* MovementOf(UnkActor* actor) {
    return reinterpret_cast<UnkSphereMovement_l42ac8c*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_710042b0bc>(actor));
}

// The actor's AI when it is a commander's, or null.
static inline UnkChozoWarriorAI_b66a2* CommanderAI(UnkActor* actor) {
    ReflectedObject* component = static_cast<ReflectedObject*>(actor->field_0x240);
    UnkChozoWarriorAI_b66a2* commander = reinterpret_cast<UnkChozoWarriorAI_b66a2*>(component);
    if (component && !fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()))
        commander = nullptr;
    return commander;
}

// Turns an actor to the angles `angles` (vtable slot 0xd8; the callers pass true).
static inline void SetAngles(UnkActor* actor, const Vector3* angles, bool flag) {
    reinterpret_cast<void (*)(UnkActor*, const Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, angles, flag);
}

// The angles of the direction a transform faces (its third column).
static inline Vector3 FacingAngles(Transform* transform) {
    const Matrix44& matrix = transform->GetMatrix();
    return fn_710007a7f0(Vector3(matrix.m[2], matrix.m[6], matrix.m[10]));
}

// The x axis of a rotation matrix (its first column).
static inline Vector3 XAxis(const UnkMatrix44Words& rotation) {
    const Matrix44& m = reinterpret_cast<const Matrix44&>(rotation);
    return Vector3(m.m[0], m.m[4], m.m[8]);
}

void fn_710042ac8c(UnkShardsAttack_l42ac8c* self) {
    if (self->sphere && self->sphere->target) {
        UnkSphereMovement_l42ac8c* movement = MovementOf(self->Sphere());
        if (!movement)
            return;
        movement->Release();
        fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x2376ca3f9e17e420, false);
        return;
    }

    UnkActorDefFactory* factory = g_unk_71726a0220;
    base::global::StringPoolEntry* name = g_unk_71726c7590.data;
    ++name->reads;
    const char* path = reinterpret_cast<const char*>(&name->String());
    UnkSphereDefType_l42ac8c type;
    type.id = g_unk_7172a0ba48;
    UnkWeakTarget* actor = reinterpret_cast<UnkWeakTarget*>(
        fn_710119438c(factory, path, &g_unk_71726c7590,
                      reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
    AssignRef(&self->sphere, GetWeakHandle(actor));

    UnkChozoWarriorAI_b66a2* commander = CommanderAI(self->owner);
    if (!self->Sphere() || !commander)
        return;

    Transform* transform = reinterpret_cast<Transform*>(self->owner->field_0x38);
    Vector3 position;
    position = transform->GetTranslation();
    Vector3 angles = FacingAngles(transform);
    // The ends of the commander's range.
    f32 start;
    f32 end;
    CAIComponent_GetPathFirstLegStartX(commander, &start);
    fn_71010fc284(commander, &end);
    const f32 x = start + (end - start) * 0.5f;
    const f32 y = self->owner->field_0x54 + self->tuning->height;
    Vector3 dir(x - position.x, y - position.y, 0.0f - position.z);
    const f32 length = Length(dir);

    Matrix44 launch = {};
    launch.m[15] = 1.0f;
    launch.m[10] = 1.0f;
    launch.m[5] = 1.0f;
    launch.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), g_unk_7101649450, &launch, 0)) {
        // From the launch point, along its x axis.
        position = Vector3(launch.m[3], launch.m[7], launch.m[11]);
        angles = fn_7100076acc(reinterpret_cast<const Transform*>(&launch));
        dir = XAxis(CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&launch)));
    } else {
        dir = dir * (1.0f / (length + 0.0001f));
    }
    position.z = 0.0f;
    reinterpret_cast<UnkActor*>(self->sphere->target)->vf_0xd0(&position, true);
    SetAngles(reinterpret_cast<UnkActor*>(self->sphere->target), &angles, true);

    if (UnkSphereMovement_l42ac8c* movement = MovementOf(self->Sphere())) {
        movement->direction = dir;
        movement->SetOwner(self->owner);
        movement->target_x = x;
        movement->target_y = y;
        movement->target_z = 0.0f;
    }
}

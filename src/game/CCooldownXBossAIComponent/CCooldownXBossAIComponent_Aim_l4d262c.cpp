// CCooldownXBossAIComponent unit: turns a position inside the boss's area into a -1..1 aim, moves the
// current aim towards it by a step of the lava drops attack's speed, and writes it as hFactor/vFactor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::ReflectedObject;

__attribute__((visibility("hidden"))) extern u8 g_unk_71726d8858[];

struct UnkLavaDropsAttack_l4d262c : ReflectedObject {
    u8 pad_0x8[0x110];
    f32 aim_speed;  // 0x118
};

// The boss's animation component, as far as this function reads it.
struct UnkCooldownXAnimation_l4d262c {
    u8 pad_0x0[0x80];
    u8 properties[8];  // 0x80
};

struct UnkCooldownXArea_l4d262c {
    f32 min_x, min_y;
    f32 max_x, max_y;
};

struct UnkCooldownXBoss_l4d262c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x15118];
    ReflectedObject* attack;  // 0x15150
    u8 pad_0x15158[0x4e8];
    UnkCooldownXArea_l4d262c area;  // 0x15640
    u8 pad_0x15650[0x1dc];
    UnkVec3 aim;  // 0x1582c
};
static_assert(__builtin_offsetof(UnkCooldownXBoss_l4d262c, area) == 0x15640, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBoss_l4d262c, aim) == 0x1582c, "layout");

static inline UnkCooldownXBoss_l4d262c* AsBoss(ReflectedObject* object) {
    if (!object)
        return nullptr;
    const CType* type = object->refl_GetDynamicClass();
    fn_71004cf318();
    return fn_710009d50c(type, reinterpret_cast<const CType*>(g_unk_71726d8858))
               ? reinterpret_cast<UnkCooldownXBoss_l4d262c*>(object)
               : nullptr;
}

static inline UnkLavaDropsAttack_l4d262c* AsLavaDrops(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71004add20())
               ? static_cast<UnkLavaDropsAttack_l4d262c*>(object)
               : nullptr;
}

static inline f32 Clamp01(f32 t) { return !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f; }

// A share of the area, 0 to 1, as an aim, -1 to 1.
static inline f32 ToAim(f32 share) { return Clamp01(share) * 2.0f - 1.0f; }

// `current` moved towards `target` by `step` at most.
inline f32 Approach_l4d262c(const f32& current, const f32& target, f32 step) {
    if (target > current) {
        f32 next = current + step;
        return target < next ? target : next;
    }
    f32 next = current - step;
    return target > next ? target : next;
}

// The same for each component.
inline UnkVec3 Approach_l4d262c(const UnkVec3& current, const UnkVec3& target, f32 step) {
    UnkVec3 next;
    next.x = Approach_l4d262c(current.x, target.x, step);
    next.y = Approach_l4d262c(current.y, target.y, step);
    next.z = Approach_l4d262c(current.z, target.z, step);
    return next;
}

void fn_71004d262c(UnkCooldownXBoss_l4d262c* self, f32 dt, CVector3D* position) {
    UnkCooldownXBoss_l4d262c* boss = AsBoss(static_cast<ReflectedObject*>(self->owner->field_0x240));
    auto* animation = static_cast<UnkCooldownXAnimation_l4d262c*>(self->owner->field_0x220);
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!boss || !animation || !target)
        return;

    const UnkCooldownXArea_l4d262c& area = boss->area;
    f32 left = area.min_x;
    f32 bottom = area.min_y;
    UnkVec3 wanted;
    wanted.x = ToAim((position->x - left) / (area.max_x - left));
    wanted.y = ToAim((position->y - bottom) / (area.max_y - bottom));
    wanted.z = 0.0f;

    UnkLavaDropsAttack_l4d262c* attack = AsLavaDrops(self->attack);
    {
        UnkVec3 current;
        current.x = self->aim.x;
        current.y = self->aim.y;
        current.z = 0.0f;
        UnkVec3 next = Approach_l4d262c(current, wanted, attack->aim_speed * dt);
        fn_710007b444(&self->aim, &next);
    }

    PropertyBag* properties = reinterpret_cast<PropertyBag*>(animation->properties);
    fn_710033187c(properties, CStrId("hFactor", true), self->aim.x);
    fn_710033187c(properties, CStrId("vFactor", true), self->aim.y);
}

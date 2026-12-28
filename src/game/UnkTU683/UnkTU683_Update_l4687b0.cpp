// Unit 683 (CChozoRobotSoldierDashSlashAttack): the update. Until the slash has been sent, sends it once the
// owner has moved far enough, or once another soldier (or the point it heads for) is close ahead of the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU1444.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

struct UnkAnimationComponent;
bool fn_7101178340(UnkAnimationComponent* self, u64 key);

struct UnkRefl_fn_7100468bb8;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100468bb8>(void*);

struct UnkUnit1444_o0309;

struct UnkEntity_l4687b0 {
    u8 pad_0x0[0x18];
    UnkActor* actor;
};

struct UnkEntityRef_l4687b0 {
    u8 pad_0x0[0x10];
    UnkEntity_l4687b0* entity;
};

struct UnkEntityList_l4687b0 {
    UnkEntityRef_l4687b0** data;
    u32 count;

    UnkEntityRef_l4687b0** begin() const { return data; }
    UnkEntityRef_l4687b0** end() const { return data + count; }
};

struct UnkDashSlash_l4687b0 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    f32 start_x;  // 0x30
    u8 pad_0x34[0xc];
    f32 distance;  // 0x40
    bool sent;     // 0x44
};

struct UnkMovement_l4687b0 {
    u8 pad_0x0[0x17a0];
    u8 target[8];  // 0x17a0
};

inline UnkEntity_l4687b0* EntityOf_l4687b0(UnkEntityRef_l4687b0* ref) {
    return ref ? ref->entity : nullptr;
}

inline base::math::Vector3 Position_l4687b0(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline f32 Sign_l4687b0(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

inline f32 DistanceSq_l4687b0(const base::math::Vector3& a, const base::math::Vector3& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

// Whether `to` lies on the side `from` is facing, less than 400 units away.
inline bool IsCloseAhead_l4687b0(const base::math::Vector3& from, const base::math::Vector3& to,
                                 const f32& facing) {
    return facing == Sign_l4687b0(to.x - from.x) && DistanceSq_l4687b0(from, to) < 160000.0f;
}

void fn_71004687b0(UnkDashSlash_l4687b0* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    if (self->sent)
        return;
    UnkActor* owner = self->owner;
    if (owner->field_0x220 && __builtin_fabsf(owner->field_0x44 - self->start_x) >= self->distance &&
        fn_7101178340(static_cast<UnkAnimationComponent*>(owner->field_0x220), 0xf4061ff25a2163d6))
        self->sent = UnkSendAction(self->owner->field_0x220, 0xfb7d4bc21bc9379a, 0xf4061ff25a2163d6, 0,
                                   base::global::timeline::AllLayers().bits);
    if (self->sent)
        return;
    void* own = self->owner->field_0x240;
    if (!own)
        return;
    const UnkEntityList_l4687b0* list = reinterpret_cast<const UnkEntityList_l4687b0*>(fn_710046eee4());
    for (UnkEntityRef_l4687b0* ref : *list) {
        UnkEntity_l4687b0* entity = EntityOf_l4687b0(ref);
        if (entity == own)
            continue;
        UnkActor* other = entity->actor;
        if (!other)
            continue;
        UnkActor* me = self->owner;
        const base::math::Vector3 position = Position_l4687b0(me);
        base::math::Vector3 other_position = Position_l4687b0(other);
        const f32 facing = Sign_l4687b0(
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(me->field_0x38)).m[2]);
        if (!IsCloseAhead_l4687b0(position, other_position, facing)) {
            UnkMovement_l4687b0* movement = reinterpret_cast<UnkMovement_l4687b0*>(
                base::reflection::refl_FindTyped<UnkRefl_fn_7100468bb8>(entity->actor));
            if (!movement || fn_71010cc3a4(movement) != 4)
                continue;
            other_position = fn_7100973658(reinterpret_cast<UnkUnit1444_o0309*>(movement->target));
            if (!IsCloseAhead_l4687b0(position, other_position, facing))
                continue;
        }
        self->sent = UnkSendAction(self->owner->field_0x220, 0xfb7d4bc21bc9379a, 0xf4061ff25a2163d6, 0,
                                   base::global::timeline::AllLayers().bits);
    }
}

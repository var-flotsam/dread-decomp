// CShakernautPiercingLaserAttack's unit: the attack's update. After the base update it reads the laser's origin;
// state 3 aims the laser until its time is over (then state 4), state 5 sweeps the laser until its time is over (then
// state 6) or it reaches the target, and state 6 fades the turn angle out (then state 7).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

extern const u64 g_unk_710164a660;
__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a674[];
extern CStrId g_unk_7172705c88 __attribute__((visibility("hidden")));
// The four properties the turn angle is written to.
extern CStrId g_unk_7172705cb0[4] __attribute__((visibility("hidden")));

struct UnkShakernautAI_l6a7ee4 : ReflectedObject {
    u8 pad_0x8[0x1220 - 0x8];
    bool field_0x1220;
    u8 pad_0x1221[0x14810 - 0x1221];
    base::math::CVector2D facing;  // 0x14810
};
static_assert(__builtin_offsetof(UnkShakernautAI_l6a7ee4, facing) == 0x14810, "layout");

struct UnkLaserTiming_l6a7ee4 {
    u8 pad_0x0[0xec];
    f32 aim_time;  // 0xec
    u8 pad_0xf0[0x4];
    f32 track_time;  // 0xf4
    f32 fire_time;   // 0xf8
    f32 fade_time;   // 0xfc
};

// The laser's collider.
struct UnkLaserCollider_l6a7ee4 {
    void** vtable;

    void SetMask(u32 mask) {
        reinterpret_cast<void (*)(UnkLaserCollider_l6a7ee4*, u32)>(vtable[0x60 / 8])(this, mask);
    }
};

struct UnkLaserAttack_l6a7ee4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkLaserTiming_l6a7ee4* timing;  // 0x28
    s32 state;                       // 0x30
    u8 pad_0x34[0x2c];
    f32 aim_timer;  // 0x60
    u8 pad_0x64[0x4];
    f32 fire_timer;  // 0x68
    f32 fade_timer;  // 0x6c
    u8 pad_0x70[0x4];
    Vector3 origin;  // 0x74
    u8 pad_0x80[0x1c];
    Vector3 target;  // 0x9c
    f32 angle;       // 0xa8
    u8 pad_0xac[0x4];
    s32 side;  // 0xb0
    u8 pad_0xb4[0x4];
    UnkLaserCollider_l6a7ee4* collider;  // 0xb8
};
static_assert(__builtin_offsetof(UnkLaserAttack_l6a7ee4, collider) == 0xb8, "layout");

// What the target's +0x208 component holds at +0x2d08: a state.
struct UnkTargetState_l6a7ee4 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkTargetComponent_l6a7ee4 {
    u8 pad_0x0[0x2d08];
    UnkTargetState_l6a7ee4* state;
};

struct UnkShakernautLaserState_ovb0037;
struct UnkShakernautLaserAttack_ovb0037;
struct UnkPiercingLaserAttack_l6a89b4;
struct UnkPiercingAttack;
struct UnkLaserAttack;
struct UnkShakernautAI_l6a6eac;
struct UnkShakernaut_l6af8ec;
struct UnkShape;
void fn_71006a7448(UnkShakernautLaserState_ovb0037* self, s32 state);
void fn_71006a7afc(UnkShakernautLaserState_ovb0037* self, CStrId id, bool flag);
void fn_71006a84dc(UnkLaserAttack_l6a7ee4* self, Vector3 target, f32 dt);
void fn_71006a8760(UnkLaserAttack* self);
void fn_71006a89b4(UnkPiercingLaserAttack_l6a89b4* self);
bool fn_71006a8d94(UnkPiercingAttack* self);
void CShakernautPiercingLaserAttack_PlayLaserToGroundShockInitByFacing(UnkShakernautLaserAttack_ovb0037* self);
bool fn_71006b03f4(UnkShakernautAI_l6a6eac* ai, const Vector3* from, f32 angle, Vector3* out);
bool fn_71006af8ec(UnkShakernaut_l6af8ec* self, const base::math::CVector3D* from, const base::math::CVector3D* to,
                   UnkShape* shape, bool* out);

template <class T, const CClass* (*Class)()>
static inline T* CastTo(void* object) {
    auto* reflected = static_cast<ReflectedObject*>(object);
    return fn_710009d50c(reflected->refl_GetDynamicClass(), Class()) ? static_cast<T*>(reflected) : nullptr;
}

static inline Vector3 Position(const UnkActor* actor) {
    return reinterpret_cast<const Transform*>(actor->field_0x38)->GetTranslation();
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return from * (1.0f - t) + to * t;
}

// Switches to state 4, whose animation this plays.
static inline void EndAim(UnkLaserAttack_l6a7ee4* self) {
    self->state = 4;
    fn_71006a7afc(reinterpret_cast<UnkShakernautLaserState_ovb0037*>(self), g_unk_7172705c88, false);
}

// Whether the target's component at +0x208 is in state 3.
static inline bool IsTargetHeld(UnkLaserAttack_l6a7ee4* self) {
    if (!fn_7100d7c990(self->owner)->field_0x208)
        return false;
    UnkTargetState_l6a7ee4* state =
        static_cast<UnkTargetComponent_l6a7ee4*>(fn_7100d7c990(self->owner)->field_0x208)->state;
    return state && state->state == 3;
}

// Whether `to` is closer to `from`, where the owner is, than the radius of the owner's movement.
static inline bool IsWithinRadius(UnkActor* owner, const Vector3& from, const Vector3& to) {
    if (!owner->field_0x218)
        return false;
    f32 radius = fn_7100977b20(owner->field_0x218);
    return radius * radius > DistanceSq(from, to);
}

void fn_71006a7ee4(UnkLaserAttack_l6a7ee4* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    fn_710117364c(self->owner->field_0x228, &g_unk_710164a660,
                  reinterpret_cast<UnkGrappleAnswer_b50*>(&self->origin));
    UnkShakernautAI_l6a7ee4* ai = nullptr;
    if (self->owner->field_0x240)
        ai = CastTo<UnkShakernautAI_l6a7ee4, fn_71006ad0a4>(self->owner->field_0x240);
    switch (self->state) {
    case 3: {
        self->aim_timer += dt;
        if (self->aim_timer >= self->timing->aim_time) {
            self->aim_timer = 0.0f;
            EndAim(self);
            break;
        }
        if (!(self->aim_timer <= self->timing->track_time))
            break;
        Vector3 spot(0.0f, 0.0f, 0.0f);
        Vector3 from = self->origin;
        bool found = fn_71006b03f4(reinterpret_cast<UnkShakernautAI_l6a6eac*>(ai), &from, self->angle, &spot);
        // The laser follows the target while it is out of the owner's radius and on the side the laser is on.
        bool clear = false;
        if (!IsTargetHeld(self) &&
            static_cast<UnkShakernautAI_l6a7ee4*>(self->owner->field_0x240)->field_0x1220) {
            clear = true;
            if (UnkActor* target = fn_7100d7c990(self->owner)) {
                Vector3 owner_position = Position(self->owner);
                Vector3 target_position = Position(target);
                if (IsWithinRadius(self->owner, owner_position, target_position)) {
                    clear = false;
                } else {
                    Vector3 direction = Normalized(target_position - owner_position);
                    Vector3 right(1.0f, 0.0f, 0.0f);
                    Vector3 side = self->side == 2 ? right : -right;
                    clear = !(Dot(direction, side) < 0.0f);
                }
            }
        }
        bool reachable = true;
        UnkLavaDropsShape_A2_b71 shape(g_unk_710164a674, 10.0f);
        clear &= fn_71006af8ec(reinterpret_cast<UnkShakernaut_l6af8ec*>(ai),
                               reinterpret_cast<const base::math::CVector3D*>(&self->origin),
                               reinterpret_cast<const base::math::CVector3D*>(&spot),
                               reinterpret_cast<UnkShape*>(&shape), &reachable);
        if (UnkActor* target = fn_7100d7c990(self->owner)) {
            Vector3 direction = Normalized(Position(target) - Position(self->owner));
            Vector3 facing(ai->facing.x, ai->facing.y, 0.0f);
            clear &= !(Dot(facing, direction) < 0.0f);
        }
        if (found & clear)
            self->target = spot;
        fn_71006a84dc(self, self->target, dt);
        fn_71006a8760(reinterpret_cast<UnkLaserAttack*>(self));
        break;
    }
    case 5:
        self->fire_timer += dt;
        if (self->fire_timer >= self->timing->fire_time) {
            self->fire_timer = 0.0f;
            fn_71006a7448(reinterpret_cast<UnkShakernautLaserState_ovb0037*>(self), 6);
            break;
        }
        fn_71006a89b4(reinterpret_cast<UnkPiercingLaserAttack_l6a89b4*>(self));
        if (fn_71006a8d94(reinterpret_cast<UnkPiercingAttack*>(self))) {
            if (self->collider)
                self->collider->SetMask(0);
            CShakernautPiercingLaserAttack_PlayLaserToGroundShockInitByFacing(
                reinterpret_cast<UnkShakernautLaserAttack_ovb0037*>(self));
        }
        break;
    case 6:
        self->fade_timer += dt;
        self->angle = Lerp(self->angle, 0.0f, self->fade_timer / self->timing->fade_time);
        for (const CStrId& property : g_unk_7172705cb0) {
            auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
            fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), property, self->angle);
        }
        if (self->fade_timer >= self->timing->fade_time) {
            self->fade_timer = 0.0f;
            fn_71006a7448(reinterpret_cast<UnkShakernautLaserState_ovb0037*>(self), 7);
        }
        break;
    }
}

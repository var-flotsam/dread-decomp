// build-flags: debug-info
// CShelmitPlasmaRayAttack's unit: the attack's update. Walks its states: waiting (1), choosing the moment to fire by
// the target's distance and aim (2, 3), firing the ray and ending it when its time is up (4 to 6), and, for the
// sheltered Shelmit, keeping the aim and the looping actions going (7 to 9).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CGunComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1055.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "game_s2/UnkSpitAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::timeline::AllLayers;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// The other functions of the attack, as their files define them.
struct UnkPlasmaRayAttack_ovb0126;
struct UnkPlasmaRayNav_ovb0126;
struct CShelmitPlasmaRayAttack_b34;
struct UnkRayStart_l6b56a0;
bool fn_71006b5c00(UnkPlasmaRayAttack_ovb0126* self);
void fn_71006b430c(UnkPlasmaRayAttack_ovb0126* self);
void CShelmitPlasmaRayAttack_SendNavigationParamsByTargetXDistance(UnkPlasmaRayNav_ovb0126* self, bool flag);
void CShelmitPlasmaRayAttack_RemovePlasmaRayColliderAndEffects(CShelmitPlasmaRayAttack_b34* self);
void fn_71006b56a0(UnkRayStart_l6b56a0* self);

struct UnkActorTracker_l6bd1e0;
void fn_71006ba61c(void* self);
bool fn_71006bd1e0(UnkActorTracker_l6bd1e0* self, UnkActor* actor);

// The two firing actions, reached through the GOT.
extern const u64 g_unk_710164a6e8;
extern const u64 g_unk_710164a6f0;

// The animation's main track.
static const u64 kMainTrack = 0xf4061ff25a2163d6;

template <class T>
struct UnkOpt_l6b4b88 {
    T value;
    bool set;

    UnkOpt_l6b4b88() : set(false) {}
    void Set(T v) {
        value = v;
        set = true;
    }
};

// A direction that may be unset: its value and flag.
struct UnkOptVec3Data_l6b4b88 {
    Vector3 value;
    bool set;
};

// The optional wrapper: constructing it clears the value and the flag (up to the flag, 13 bytes).
struct UnkOptVec3_l6b4b88 : UnkOptVec3Data_l6b4b88 {
    void Clear() {
        value = Vector3(0.0f, 0.0f, 0.0f);
        set = false;
    }
    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
};

// The block handed to the navigation (fn_71006f4b0c), without what its kinds add.
struct UnkNavParams_l6b4b88 {
    void** vtable;
    UnkOptVec3_l6b4b88 dir;          // 0x8
    UnkOpt_l6b4b88<f32> field_0x18;  // 0x18
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34

    explicit UnkNavParams_l6b4b88(void** kind_vtable) : field_0x18(), field_0x20(0), field_0x28(0), field_0x30(false) {
        dir.Clear();
        vtable = kind_vtable;
    }
};

// The kind-5 block.
struct UnkNavParams5_l6b4b88 : UnkNavParams_l6b4b88 {
    UnkOpt_l6b4b88<bool> field_0x38;
    UnkOpt_l6b4b88<bool> field_0x3a;
    UnkOpt_l6b4b88<bool> field_0x3c;

    UnkNavParams5_l6b4b88() : UnkNavParams_l6b4b88(g_unk_7101a25b10 + 2) { kind = 5; }
};
static_assert(__builtin_offsetof(UnkNavParams5_l6b4b88, field_0x3c) == 0x3c, "layout");

struct UnkShelmitAI_l6b4b88 {
    u8 pad_0x0[0x1610];
    ReflectedObject* char_class;  // 0x1610
    u8 pad_0x1618[0x14794 - 0x1618];
    bool field_0x14794;
    f32 delay;  // 0x14798
    u8 pad_0x1479c[0xc];
    f32 field_0x147a8;
};
static_assert(__builtin_offsetof(UnkShelmitAI_l6b4b88, field_0x147a8) == 0x147a8, "layout");

struct UnkRayMovement_l6b4b88 {
    void** vtable;
    u8 pad_0x8[0x68];
    Vector3 dir;  // 0x70
    u8 pad_0x7c[0xf9 - 0x7c];
    bool field_0xf9;

    void vf_0x260() { reinterpret_cast<void (*)(UnkRayMovement_l6b4b88*)>(vtable[0x260 / 8])(this); }
    void SetField0xf9(bool v) {
        if (field_0xf9 != v) {
            field_0xf9 = v;
            vf_0x260();
        }
    }
};

struct UnkRayAim_l6b4b88 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

// The attack's definition: distances and times.
struct UnkRayData_l6b4b88 {
    u8 pad_0x0[0xec];
    f32 range;           // 0xec
    f32 range_aimed_at;  // 0xf0
    f32 aim_min_y;       // 0xf4
    f32 fire_time;       // 0xf8
    f32 leave_distance;  // 0xfc
};

struct UnkRayUpdate_l6b4b88 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkRayData_l6b4b88* data;  // 0x28
    u32 state;                 // 0x30
    u8 pad_0x34[0x3c];
    bool fire_ready;    // 0x70
    bool target_close;  // 0x71
    u8 pad_0x72[2];
    f32 fire_time;  // 0x74
    u8 pad_0x78[0x24];
    CVector3D target_pos;  // 0x9c
    f32 stay_time;         // 0xa8
};
static_assert(__builtin_offsetof(UnkRayUpdate_l6b4b88, stay_time) == 0xa8, "layout");

// Who may act now: the actor held by a weak handle.
struct UnkTurnQueue_l6b4b88 {
    void* field_0x0;
    WeakHandle* handle;  // 0x8
    u8 pad_0x10[0x70];

    UnkActor* Holder() const { return handle ? reinterpret_cast<UnkActor*>(handle->target) : nullptr; }
    bool IsHeldBy(UnkActor* actor) const {
        UnkActor* holder = Holder();
        return holder == actor && holder;
    }
};

// The manager's two queues the Shelmits take turns with.
struct UnkManagerQueues_l6b4b88 {
    u8 pad_0x0[0x3f0];
    UnkTurnQueue_l6b4b88 field_0x3f0;
    UnkTurnQueue_l6b4b88 field_0x470;
};

static inline UnkManagerQueues_l6b4b88* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return reinterpret_cast<UnkManagerQueues_l6b4b88*>(m);
}

static inline UnkAnimationComponent* Animation(UnkActor* owner) {
    return owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
}

static inline UnkActorTarget* AsTarget(UnkAnimationComponent* animation) {
    return reinterpret_cast<UnkActorTarget*>(animation);
}

// The owner's AI component when it is a Shelmit's.
static inline UnkShelmitAI_l6b4b88* ShelmitAI(UnkActor* owner) {
    ReflectedObject* ai = owner ? static_cast<ReflectedObject*>(owner->field_0x240) : nullptr;
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006b98c0())
               ? reinterpret_cast<UnkShelmitAI_l6b4b88*>(ai)
               : nullptr;
}

// The AI's character class when it is a Shelmit's.
static inline ReflectedObject* ShelmitCharClass(UnkShelmitAI_l6b4b88* ai) {
    ReflectedObject* char_class = ai ? ai->char_class : nullptr;
    return char_class && fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71006b8744()) ? char_class : nullptr;
}

static inline f32 Square(f32 v) {
    return v * v;
}

inline CVector3D Position_l6b4b88(const UnkActor* actor) {
    CVector3D pos = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return pos;
}

inline CVector3D Forward(UnkActor* actor) {
    const base::math::Matrix44& m = reinterpret_cast<Transform*>(actor->field_0x38)->GetMatrix();
    CVector3D forward = {m.m[2], m.m[6], m.m[10]};
    return forward;
}

static inline void PlayOnMainTrack(UnkAnimationComponent* animation, UnkFlags_7101176ea8 mode, u64 id, UnkFlags_7101176ea8 layers) {
    CAnimationComponent_SendActionToTrack(animation, id, kMainTrack,
                                          reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&mode),
                                          &g_action_blend_time_default, &g_anim_time_ref_start,
                                          reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

// Whether the target aims its gun up, at the sheltered Shelmit, with the weapon that calls for it.
static inline bool IsAimedAt(UnkRayUpdate_l6b4b88* self, UnkActor* target) {
    UnkGunComponent* gun = static_cast<UnkGunComponent*>(target->field_0x2a8);
    UnkRayAim_l6b4b88* aim = static_cast<UnkRayAim_l6b4b88*>(target->field_0x2b0);
    if (!gun || !aim)
        return false;
    u64 weapon = fn_71008407fc(gun)->data->Key();
    CVector3D dir = Forward(target);
    fn_710034f54c(aim, 3, reinterpret_cast<UnkBeamVec_ovb0138*>(&dir));
    return (aim->field_0x360 || dir.y > self->data->aim_min_y) && weapon == 0x903b68141b618040;
}

void fn_71006b4b88(UnkRayUpdate_l6b4b88* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkShelmitAI_l6b4b88* ai = ShelmitAI(self->owner);
    ReflectedObject* char_class = ShelmitCharClass(ai);
    UnkAnimationComponent* animation = Animation(self->owner);
    void* navigation = self->owner ? self->owner->field_0x298 : nullptr;
    UnkRayMovement_l6b4b88* movement =
        self->owner ? static_cast<UnkRayMovement_l6b4b88*>(self->owner->field_0x218) : nullptr;
    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    if (!navigation || !animation || !char_class || !movement || !target || !self->data)
        return;

    switch (self->state) {
    case 1:
        CShelmitPlasmaRayAttack_SendNavigationParamsByTargetXDistance(reinterpret_cast<UnkPlasmaRayNav_ovb0126*>(self), true);
        if (ai->delay <= 0.001f)
            self->state = 2;
        break;
    case 2: {
        CVector3D d = Position_l6b4b88(target) - Position_l6b4b88(self->owner);
        f32 range = self->data->range;
        if (IsAimedAt(self, target))
            range = self->data->range_aimed_at;
        if ((!(__builtin_fabsf(d.x) > range) && !fn_710117b348(animation, fn_7100d2b3a8()) &&
             !(base::math::Dot(d, Forward(self->owner)) < -0.001f) &&
             fn_71006bd1e0(reinterpret_cast<UnkActorTracker_l6bd1e0*>(&Manager()->field_0x470), self->owner)) ||
            (self->target_close && !fn_710117b348(animation, fn_7100d2b3a8()))) {
            self->state = 3;
            const bool close = self->target_close;
            const u64 close_action = g_unk_710164a6e8;
            const u64 action = g_unk_710164a6f0;
            PlayOnMainTrack(animation, 0, close ? close_action : action, AllLayers().bits);
            self->fire_ready = false;
        }
        CShelmitPlasmaRayAttack_SendNavigationParamsByTargetXDistance(reinterpret_cast<UnkPlasmaRayNav_ovb0126*>(self), true);
        break;
    }
    case 3:
        if (self->fire_ready)
            self->state = 4;
        break;
    case 4:
        if (!fn_710117b348(animation, fn_7100d2b3a8())) {
            self->fire_time = self->data->fire_time;
            self->state = 5;
            fn_71006ba61c(ai);
            fn_71006b56a0(reinterpret_cast<UnkRayStart_l6b56a0*>(self));
            fn_7101178e08(AsTarget(animation), 8, true, false, -1.0f);
            fn_7101178e08(AsTarget(animation), 0xc, true, false, -1.0f);
            fn_710117662c(AsTarget(animation), 0xb, 1, false, false, -1.0f);
            ai->field_0x147a8 = 0.0f;
        }
        break;
    case 5:
        if (self->fire_time > 0.001f) {
            self->fire_time -= dt;
            if (self->fire_time < 0.001f || self->target_close)
                self->state = 6;
        }
        break;
    case 6: {
        CShelmitPlasmaRayAttack_RemovePlasmaRayColliderAndEffects(reinterpret_cast<CShelmitPlasmaRayAttack_b34*>(self));
        fn_7101178e08(AsTarget(animation), 0xb, true, false, -1.0f);
        fn_7101178e08(AsTarget(animation), 0xc, true, false, -1.0f);
        fn_710117662c(AsTarget(animation), 8, 1, false, false, -1.0f);
        UnkNavParams5_l6b4b88 params;
        params.field_0x3c.Set(false);
        params.field_0x18.Set(0.0f);
        params.dir.Set(movement->dir);
        fn_71006f4b0c(navigation, &params, 1);
        ai->field_0x14794 = true;
        fn_71006bd4f0(&Manager()->field_0x470, self->owner);
        UnkSendAction(animation, 0x239baa099c8bd43a, kMainTrack, 0, AllLayers().bits);
        self->state = 11;
        break;
    }
    case 7:
        if (fn_71006b5c00(reinterpret_cast<UnkPlasmaRayAttack_ovb0126*>(self)))
            fn_71006b430c(reinterpret_cast<UnkPlasmaRayAttack_ovb0126*>(self));
        break;
    case 8: {
        if (fn_71006b5c00(reinterpret_cast<UnkPlasmaRayAttack_ovb0126*>(self)))
            fn_71006b430c(reinterpret_cast<UnkPlasmaRayAttack_ovb0126*>(self));
        UnkNavParams5_l6b4b88 params;
        params.field_0x3c.Set(true);
        fn_71006f4b0c(navigation, &params, 1);
        if (!fn_710117ae38(animation, 0x52b2c974f41e0eae, false) &&
            !fn_710117ae38(animation, 0x1492f2da55892351, false))
            UnkSendAction(animation, 0x52b2c974f41e0eae, kMainTrack, 0, AllLayers().bits);
        break;
    }
    case 9: {
        movement->SetField0xf9(true);
        if (!fn_710117b348(animation, fn_7100cf3508()) && !fn_710117ae38(animation, 0x1492f2da55892351, false))
            UnkSendAction(animation, 0x1492f2da55892351, kMainTrack, 0, AllLayers().bits);
        if (!Manager()->field_0x3f0.IsHeldBy(self->owner))
            break;
        if (self->stay_time > 0.001f) {
            self->stay_time -= dt;
            const f32 distance_sq = base::math::LengthSq(Position_l6b4b88(target) - self->target_pos);
            const f32 limit = Square(self->data->leave_distance);
            if (!(distance_sq > limit))
                break;
        }
        fn_71006bd4f0(&Manager()->field_0x3f0, self->owner);
        break;
    }
    case 11: {
        UnkNavParams5_l6b4b88 params;
        params.field_0x3c.Set(false);
        params.field_0x18.Set(0.0f);
        fn_71006f4b0c(navigation, &params, 1);
        fn_7101178e08(AsTarget(animation), 0xb, true, false, -1.0f);
        fn_7101178e08(AsTarget(animation), 8, true, false, -1.0f);
        fn_7101178e08(AsTarget(animation), 0xc, true, false, -1.0f);
        break;
    }
    }
}

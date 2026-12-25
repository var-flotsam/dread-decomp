// CScorpiusAIComponent unit: the component's update. After the base and own steps it enters or leaves the stage as a
// tunable says, times the regenerating mask track or starts the mask step while the owner faces its target, updates
// the body's collider and orders the owner's and the target's layers by which stands to the right.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CAttackComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/CGrabComponent.h"
#include "game/CScorpiusAIComponent.h"
#include "game/CScorpiusAIComponentLayout.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttackComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU1501.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkScorpiusAI_b59a4;
void fn_7100695f64(UnkScorpiusAI_b59a4* self);
struct UnkScorpiusAI;
bool fn_7100696088(UnkScorpiusAI* ai);
void fn_7100695900(CScorpiusAIComponent* self);
void fn_7100695d78(CScorpiusAIComponent* self, f32 dt);

extern CStrId g_unk_71727041f0 __attribute__((visibility("hidden")));  // the body's collider name

struct UnkScorpiusTunables_l69554c {
    u8 pad_0x0[0x5c];
    s32 stage_mode;  // 0x5c: 0 by the started flag, 1 always entered, 2 always left
};

struct UnkVec3_l69554c {
    f32 x, y, z;
    UnkVec3_l69554c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

inline UnkVec3_l69554c operator-(const UnkVec3_l69554c& a, const UnkVec3_l69554c& b) {
    return UnkVec3_l69554c(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline f32 Dot(const UnkVec3_l69554c& a, const UnkVec3_l69554c& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// The collider looked up by name; slot 0x60 takes a state value.
struct UnkScorpiusCollider_l69554c {
    void** vtable;
    void vf_0x60(s32 value) {
        reinterpret_cast<void (*)(UnkScorpiusCollider_l69554c*, s32)>(vtable[0x60 / 8])(this, value);
    }
};

struct UnkScorpiusAttack_l69554c : ReflectedObject {
    bool vf_0xe8() {
        void** vtable = *reinterpret_cast<void***>(this);
        return reinterpret_cast<bool (*)(UnkScorpiusAttack_l69554c*)>(vtable[0xe8 / 8])(this);
    }
};

// The owner as the mask's update reads it.
struct UnkScorpiusOwner_l69554c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x30];
    void* attack;  // 0x258: what fn_7101136308 tests
};

struct UnkTargetMovement_l69554c {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

// The target's movement as Samus's, or null when it is another kind.
static inline ReflectedObject* AsSamusMovement(ReflectedObject* movement) {
    return fn_710009d50c(movement->refl_GetDynamicClass(), fn_71009dda1c()) ? movement : nullptr;
}

// The translation column of an actor's transform.
static inline UnkVec3_l69554c Position(const UnkActor* actor) {
    return UnkVec3_l69554c(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline UnkAnimationComponent* AnimationOf(UnkActor* actor) {
    return static_cast<UnkAnimationComponent*>(actor->field_0x220);
}

static inline bool InRegeneratingMaskTrack(CScorpiusAIComponent* self) {
    UnkAnimationComponent* animation = AnimationOf(self->entity);
    return animation && fn_710117b348(animation, fn_7100c4b288());
}

// Whether the attack running now is a Scorpius attack that can't be interrupted.
static inline bool IsAttackLocked(CScorpiusAIComponent* self) {
    auto* current = static_cast<UnkScorpiusAttack_l69554c*>(self->entity->field_0x278->field_0x1a0);
    return current && fn_710009d50c(current->refl_GetDynamicClass(), fn_710068629c()) && !current->vf_0xe8();
}

// Whether the target can be reached and stands in front of the owner.
static inline bool FacesTarget(CScorpiusAIComponent* self) {
    UnkActor* target = fn_7100d7c990(self->entity);
    if (!target)
        return false;
    UnkPlayerMovementCache* movement = target->field_0x200;
    if (!movement)
        return false;
    UnkHelper* samus = reinterpret_cast<UnkHelper*>(AsSamusMovement(reinterpret_cast<ReflectedObject*>(movement)));
    if (reinterpret_cast<UnkTargetMovement_l69554c*>(movement)->field_0xf9 && !(samus && fn_71009e6434(samus)))
        return false;
    UnkVec3_l69554c to_target = Position(target) - Position(self->entity);
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->entity->field_0x38));
    UnkVec3_l69554c forward(m.m[2], m.m[6], m.m[10]);
    return Dot(to_target, forward) > 0.5f;
}

// While the mask can regenerate: times its track, or in phase 2 starts the mask step once the owner faces its target,
// unless the owner turns, grabs or runs (or failed) an attack that can't be interrupted.
static inline void UpdateMask(CScorpiusAIComponent* self, f32 dt) {
    if (self->field_0x14cc0 && InRegeneratingMaskTrack(self)) {
        if (fn_7100696088(reinterpret_cast<UnkScorpiusAI*>(self)))
            self->field_0x14cd4 += dt;
        return;
    }
    if (!self->field_0x14cc0)
        return;
    bool locked = false;
    auto* owner = reinterpret_cast<UnkScorpiusOwner_l69554c*>(self->entity);
    void* attack = owner->attack;
    UnkAnimationComponent* animation = owner->animation;
    if (owner && attack && animation) {
        if (fn_710117b348(animation, fn_7100d2b3a8()))
            return;
        if (fn_7101136308(attack) || fn_710117b348(animation, fn_7100c0d1d8()))
            locked = IsAttackLocked(self);
    }
    if (self->phase == 2) {
        void* grab = self->entity->field_0x260;
        if (!locked && !(grab && fn_710113d83c(grab)) && FacesTarget(self))
            fn_7100695f64(reinterpret_cast<UnkScorpiusAI_b59a4*>(self));
    }
}

void fn_710069554c(CScorpiusAIComponent* self, f32 dt) {
    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
    fn_7100695900(self);
    fn_7100695d78(self, dt);

    switch (reinterpret_cast<const UnkScorpiusTunables_l69554c*>(&g_tunable_char_class_scorpius_ai_component)->stage_mode) {
    case 2:
        fn_7100692c8c(self, false, true);
        break;
    case 1:
        fn_71006935a4(self, false, true);
        break;
    case 0:
        if (self->started)
            fn_71006935a4(self, false, true);
        else
            fn_7100692c8c(self, false, true);
        break;
    }

    UpdateMask(self, dt);

    if (self->field_0x14cd0) {
        UnkActor* owner = self->entity;
        if (owner->field_0x2a0 && owner->field_0x220)
            reinterpret_cast<UnkScorpiusCollider_l69554c*>(fn_7100864194(owner->field_0x2a0, &g_unk_71727041f0))
                ->vf_0x60(0x180);
    }

    UnkActorTarget* own_layers = static_cast<UnkActorTarget*>(self->entity->field_0x220);
    UnkActorTarget* target_layers = static_cast<UnkActorTarget*>(fn_7100d7c990(self->entity)->field_0x220);
    bool right = Position(self->entity).x > Position(fn_7100d7c990(self->entity)).x;
    u32 cleared = right ? 5 : 4;
    u32 set = right ? 4 : 5;
    fn_7101178e08(own_layers, cleared, false, false, -1.0f);
    fn_710117662c(own_layers, set, 1, false, false, -1.0f);
    fn_7101178e08(target_layers, cleared, false, false, -1.0f);
    fn_710117662c(target_layers, set, 1, false, false, -1.0f);

    if (self->field_0x14cfc >= 0.0f)
        self->field_0x14cfc += dt;
}

// CBatalloonAIComponent's unit (unit 583): while the owner stays where it was in state 4 and its movement's
// animation plays (not kind 11), a timer runs and past 0.5 resets the state's path; then the owner's position
// is stored. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkBatalloonState_l3de5f4 {
    u8 pad_0x0[0x10];
    s32 kind;  // +0x10
    u8 pad_0x14[0x1f4];
    u8 path[0x8];  // +0x208
};

struct UnkBatalloonStateSlot_l3de5f4 {
    u8 pad_0x0[0x10];
    UnkBatalloonState_l3de5f4* state;  // +0x10
};

struct UnkBatalloonStates_l3de5f4 {
    u8 pad_0x0[0xb0];
    UnkBatalloonStateSlot_l3de5f4** current;  // +0xb0
};

struct UnkBatalloonAnimDef_l3de5f4 {
    u8 pad_0x0[0x30];
    u64 id;  // +0x30
};

struct UnkBatalloonMovement_l3de5f4 {
    u8 pad_0x0[0xc0];
    UnkBatalloonAnimDef_l3de5f4* anim;  // +0xc0
};

struct UnkBatalloonMovementHolder_l3de5f4 {
    u8 pad_0x0[0x10];
    ReflectedObject* movement;  // +0x10
};

struct UnkBatalloonPos_l3de5f4 {
    f32 x, y, z;
};

struct UnkBatalloonOwner_l3de5f4 {
    u8 pad_0x0[0x44];
    f32 x;  // +0x44
    u8 pad_0x48[0xc];
    f32 y;  // +0x54
    u8 pad_0x58[0xc];
    f32 z;  // +0x64
    u8 pad_0x68[0x1b0];
    UnkBatalloonMovementHolder_l3de5f4* movementHolder;  // +0x218
    UnkAnimationComponent* animation;                     // +0x220
    u8 pad_0x228[0x70];
    UnkBatalloonStates_l3de5f4* states;  // +0x298

    UnkBatalloonPos_l3de5f4 GetPos() const { return UnkBatalloonPos_l3de5f4{x, y, z}; }
};

struct UnkBatalloonAIComponent {
    u8 pad_0x0[0x30];
    UnkBatalloonOwner_l3de5f4* owner;  // +0x30
    u8 pad_0x38[0x146c0];
    UnkBatalloonPos_l3de5f4 last_pos;  // +0x146f8
    f32 rest_time;                     // +0x14704
};
static_assert(__builtin_offsetof(UnkBatalloonAIComponent, last_pos) == 0x146f8, "");

// Whether `value` lies within 0.001 of `center`.
inline bool IsNearTo_l3de5f4(f32 value, f32 center) {
    return center - 0.001f <= value && center + 0.001f >= value;
}

// The owner's current state, if any.
static inline UnkBatalloonState_l3de5f4* GetState_l3de5f4(const UnkBatalloonOwner_l3de5f4* owner) {
    UnkBatalloonStates_l3de5f4* states = owner->states;
    if (!states)
        return nullptr;
    UnkBatalloonStateSlot_l3de5f4* slot = *states->current;
    return slot ? slot->state : nullptr;
}

static inline UnkBatalloonMovement_l3de5f4* AsMovement_l3de5f4(ReflectedObject* object) {
    const CType* type = object->refl_GetDynamicClass();
    return fn_710009d50c(type, fn_710095629c()) ? reinterpret_cast<UnkBatalloonMovement_l3de5f4*>(object)
                                                : nullptr;
}

static inline void UpdateRestTimer_l3de5f4(UnkBatalloonAIComponent* self, f32 dt) {
    const UnkBatalloonOwner_l3de5f4* owner = self->owner;
    UnkBatalloonState_l3de5f4* state = GetState_l3de5f4(owner);
    if (state && state->kind == 4 && IsNearTo_l3de5f4(owner->x, self->last_pos.x) &&
        IsNearTo_l3de5f4(owner->y, self->last_pos.y) && IsNearTo_l3de5f4(owner->z, self->last_pos.z)) {
        UnkAnimationComponent* animation = owner->animation;
        UnkBatalloonMovement_l3de5f4* movement = AsMovement_l3de5f4(owner->movementHolder->movement);
        if (animation && movement && fn_710117ae38(animation, movement->anim->id, false)) {
            const bool resting = !fn_7101178e6c(reinterpret_cast<UnkTakumakuComponent*>(animation), 11);
            f32& rest_time = self->rest_time;
            if (resting) {
                rest_time += dt;
                if (!(rest_time > 0.5f))
                    return;
                fn_71002adc8c(state->path);
            }
            rest_time = 0.0f;
            return;
        }
    }
    self->rest_time = 0.0f;
}

void fn_71003de5f4(UnkBatalloonAIComponent* self, f32 dt) {
    UpdateRestTimer_l3de5f4(self, dt);
    self->last_pos = self->owner->GetPos();
}

// CBatalloonAIComponent's unit (tools/tu_map.py unit 583): while the owner stands still in state 4 and its
// enemy movement's animation plays (not kind 11), a timer runs; past 0.5 it resets the state's path. Then it
// stores the owner's position for the next frame.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkBatalloonAIComponent;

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
};

struct UnkBatalloonPos_l3de5f4 {
    f32 x, y, z;
};

struct UnkBatalloonRest_l3de5f4 {
    UnkBatalloonPos_l3de5f4 lastPos;
    f32 time;
};

struct UnkBatalloonAI_l3de5f4 {
    u8 pad_0x0[0x30];
    UnkBatalloonOwner_l3de5f4* owner;  // +0x30
    u8 pad_0x38[0x146c0];
    UnkBatalloonRest_l3de5f4 rest;  // +0x146f8
};
static_assert(__builtin_offsetof(UnkBatalloonAI_l3de5f4, rest) == 0x146f8, "");

static inline bool Near_l3de5f4(f32 a, f32 b) {
    f32 lo = a - 0.001f;
    f32 hi = a + 0.001f;
    return lo <= b && hi >= b;
}

// Whether the owner still stands at `pos`, within 0.001 per axis.
inline bool Near_l3de5f4(const UnkBatalloonPos_l3de5f4& pos, const UnkBatalloonOwner_l3de5f4& owner) {
    return Near_l3de5f4(pos.x, owner.x) && Near_l3de5f4(pos.y, owner.y) && Near_l3de5f4(pos.z, owner.z);
}

// The owner's current state, if any.
static inline UnkBatalloonState_l3de5f4* GetState(UnkBatalloonOwner_l3de5f4* owner) {
    UnkBatalloonStates_l3de5f4* states = owner->states;
    if (!states)
        return nullptr;
    UnkBatalloonStateSlot_l3de5f4* slot = *states->current;
    return slot ? slot->state : nullptr;
}

void fn_71003de5f4(UnkBatalloonAIComponent* component, f32 dt) {
    UnkBatalloonAI_l3de5f4* self = reinterpret_cast<UnkBatalloonAI_l3de5f4*>(component);
    UnkBatalloonRest_l3de5f4* rest = &self->rest;
    UnkBatalloonOwner_l3de5f4* owner = self->owner;

    bool reset = true;
    UnkBatalloonState_l3de5f4* state = GetState(owner);
    if (state && state->kind == 4 && Near_l3de5f4(rest->lastPos, *owner)) {
        UnkAnimationComponent* animation = owner->animation;
        ReflectedObject* object = owner->movementHolder->movement;
        const CType* type = object->refl_GetDynamicClass();
        UnkBatalloonMovement_l3de5f4* movement =
            fn_710009d50c(type, fn_710095629c()) ? reinterpret_cast<UnkBatalloonMovement_l3de5f4*>(object) : nullptr;
        if (animation && movement && fn_710117ae38(animation, movement->anim->id, false)) {
            if (!fn_7101178e6c(reinterpret_cast<UnkTakumakuComponent*>(animation), 11)) {
                f32 time = rest->time + dt;
                rest->time = time;
                if (time > 0.5f)
                    fn_71002adc8c(state->path);
                else
                    reset = false;
            }
        }
    }
    if (reset)
        rest->time = 0.0f;

    owner = self->owner;
    rest->lastPos.x = owner->x;
    rest->lastPos.y = owner->y;
    rest->lastPos.z = owner->z;
}

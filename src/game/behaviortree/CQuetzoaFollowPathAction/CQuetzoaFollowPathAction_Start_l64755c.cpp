// behaviortree::CQuetzoaFollowPathAction's unit (970): the action's start. Keeps the owner's velocity, brings the
// movement's own to the part of its top speed it has along the way it faces, and sends the navigation a follow-path
// request (kind 2) along the Quetzoa AI's path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CMovementComponent.h"
#include "game/UnkFollowPathRequest.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

// Keeps a counted reference for as long as it lives.
struct UnkHeldRef_l64755c {
    WeakHandle* handle;

    explicit UnkHeldRef_l64755c(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldRef_l64755c() { ResetRef(&handle); }

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};

struct UnkPathHolder_l64755c {
    u8 pad_0x0[0x30];
    u8 path[8];  // 0x30
};

// The Quetzoa AI's path state.
struct UnkPathState_l64755c {
    u32 path_index;
    u8 pad_0x4[0x58 - 0x4];
    WeakHandle* target;  // 0x58
};

struct UnkQuetzoaAI_l64755c : ReflectedObject {
    u8 pad_0x8[0x14a70 - 0x8];
    UnkPathState_l64755c path_state;  // 0x14a70
};

struct UnkPathMode_l64755c {
    u8 pad_0x0[0x10];
    u32 mode;  // 0x10
};

struct UnkPathSource_l64755c {
    u8 pad_0x0[0x10];
    UnkPathMode_l64755c* mode;  // 0x10
};

struct UnkPathTarget_l64755c {
    UnkPathSource_l64755c* source;  // 0x0
    u8 pad_0x8[0x8];
    void* path;  // 0x10
};

struct UnkNavigation_l64755c {
    u8 pad_0x0[0xb0];
    UnkPathTarget_l64755c* target;  // 0xb0
};

struct UnkMovement_l64755c {
    u8 pad_0x0[0x40];
    Vector3 heading;  // 0x40
    u8 pad_0x4c[0x70 - 0x4c];
    Vector3 direction;  // 0x70
    u8 pad_0x7c[0x10c - 0x7c];
    Vector3 velocity;  // 0x10c
    f32 speed;         // 0x118

    f32 TopSpeed() { return fn_71010d0c64(reinterpret_cast<UnkMovement_l6fe9d4*>(this)); }
};

struct UnkOwner_l64755c {
    u8 pad_0x0[0x1f0];
    UnkMovement_l64755c* movement;  // 0x1f0
    u8 pad_0x1f8[0x240 - 0x1f8];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    UnkNavigation_l64755c* navigation;  // 0x298
};

struct UnkQuetzoaFollowPath_l64755c {
    u8 pad_0x0[0x18];
    UnkOwner_l64755c* owner;  // 0x18
    u8 pad_0x20[0x2c - 0x20];
    bool turning_to_path;  // 0x2c
    f32 speed_factor;      // 0x30
    bool flee;             // 0x34
    f32 speed_multiplier;  // 0x38
    f32 last_velocity[3];  // 0x3c
};

// Whether the navigation follows a path now.
static inline bool IsOnPath(const UnkPathTarget_l64755c* target) {
    return target->source && target->source->mode && target->source->mode->mode == 2 && target->path;
}

void fn_710064755c(UnkQuetzoaFollowPath_l64755c* self) {
    self->turning_to_path = false;
    self->speed_factor = 1.0f;
    {
        UnkKraidCreatureVec velocity = fn_7100d7be08(self->owner);
        self->last_velocity[0] = velocity.x;
        self->last_velocity[1] = velocity.y;
        self->last_velocity[2] = velocity.z;
    }

    auto* ai = static_cast<UnkQuetzoaAI_l64755c*>(self->owner->ai);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100649630()))
        ai = nullptr;
    UnkNavigation_l64755c* navigation = self->owner->navigation;
    UnkMovement_l64755c* movement = self->owner->movement;
    if (!ai || !navigation || !movement)
        return;

    UnkPathState_l64755c* state = &ai->path_state;
    f32 part = 0.0f;
    if (movement->speed > 0.0f && movement->TopSpeed() > 0.0f) {
        f32 ratio = movement->speed / movement->TopSpeed();
        part = !(ratio >= 1.0f) ? ratio : 1.0f;
    }
    f32 top = movement->TopSpeed();
    f32 x = top * movement->heading.x;
    f32 y = top * movement->heading.y;
    f32 z = top * movement->heading.z;
    x = part * x;
    y = part * y;
    z = part * z;
    movement->velocity.x = x;
    movement->velocity.y = y;
    movement->velocity.z = z;
    movement->speed = sqrtf(x * x + y * y + z * z);

    UnkFollowPathRequest request;
    request.kind = 2;
    if (UnkWeakTarget* holder = UnkHeldRef_l64755c(state->target).Target()) {
        request.path.Set(reinterpret_cast<u64>(reinterpret_cast<UnkPathHolder_l64755c*>(holder)->path));
        request.path_index.Set(state->path_index);
        const Vector3 direction = movement->direction;
        request.direction.Set(direction);
        request.speed.Set(self->speed_multiplier);
        request.field_0x91.Set(false);
        request.field_0x93.Set(true);
        request.field_0x9f = IsOnPath(navigation->target);
        request.field_0xa0[0].flag = true;
        fn_71006f4b0c(navigation, &request, 1);
    }
}

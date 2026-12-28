// Unit 1436: picks the action a movement mode plays: the idle one while its owner stands or faces along its
// movement, else the walking one, falling back to the mode's named actions when the movement gives none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkMovement_l955564 {
    u8 pad_0x0[0x40];
    CVector3D field_0x40;
    CVector3D field_0x4c;
    u8 pad_0x58[0x24];
    f32 speed;  // 0x7c
};
static_assert(__builtin_offsetof(UnkMovement_l955564, speed) == 0x7c, "layout");

struct UnkAI_l955564 {
    u8 pad_0x0[0x1610];
    void* field_0x1610;
};

struct UnkOwner_l955564 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1a0];
    UnkMovement_l955564* movement;     // 0x218
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkAI_l955564* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkOwner_l955564, ai) == 0x240, "layout");

struct UnkDefaults_l955564 {
    u8 pad_0x0[0x148];
    CStrId action;
};

struct UnkMode_l955564 {
    u8 pad_0x0[0x30];
    UnkOwner_l955564* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkDefaults_l955564* defaults;  // 0x40
    CStrId field_0x48;              // the walking action
    CStrId field_0x50;              // the action that starts the walk
};

static inline UnkTrackMovement_ovb0021* Track(UnkMovement_l955564* movement) {
    return reinterpret_cast<UnkTrackMovement_ovb0021*>(movement);
}

// A request as this unit copies it: the action, time and start as one block, each flag set on its own.
struct UnkFlags_l955564 {
    u32 bits;

    UnkFlags_l955564& operator=(const UnkFlags_l955564& other) {
        bits = other.bits;
        return *this;
    }
};
struct UnkRequest_l955564 {
    s64 action;
    ActionBlendTime time;
    AnimTimeRef start;
    UnkFlags_l955564 insertFlags;
    UnkFlags_l955564 layers;
};
static_assert(sizeof(UnkRequest_l955564) == sizeof(ActionInsertRequest), "layout");

static inline void Assign(ActionInsertRequest* out, const ActionInsertRequest& request) {
    *reinterpret_cast<UnkRequest_l955564*>(out) = reinterpret_cast<const UnkRequest_l955564&>(request);
}

static inline void FillDefault(UnkMode_l955564* self, ActionInsertRequest* out) {
    if (out->action == -1)
        out->action = self->defaults->action.data->Key();
}

// Takes the idle action.
static inline void TakeIdle(UnkMode_l955564* self, UnkMovement_l955564* movement, ActionInsertRequest* out) {
    Assign(out, fn_71009767f4(Track(movement), true));
    FillDefault(self, out);
}

// Whether the walk has an action of its own to start with, and the walking one does not play yet.
static inline bool StartsWalk(UnkMode_l955564* self, UnkAnimationComponent* animation) {
    return self->field_0x50.data != &g_string_pool->empty &&
           fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                         reinterpret_cast<void*>(self->field_0x50.data->Key())) &&
           !fn_710117ae38(animation, self->field_0x48.data->Key(), false);
}

// Whether the owner moves along its movement's normal and off its own plane.
static inline bool IsWalking(UnkOwner_l955564* owner, UnkMovement_l955564* movement) {
    f32 normal_z = movement->field_0x4c.z;
    f32 normal_y = movement->field_0x4c.y;
    f32 normal_x = movement->field_0x4c.x;
    f32 z = movement->field_0x40.z;
    f32 y = movement->field_0x40.y;
    f32 x = movement->field_0x40.x;
    const Matrix44& m = fn_710002614c(&owner->transform);
    CVector3D forward = {m.m[2], m.m[6], m.m[10]};
    f32 along = normal_x * x + normal_y * y + normal_z * z;
    f32 ahead = x * forward.x + y * forward.y + z * forward.z;
    return along < 0.0f || ahead != 0.0f;
}

void fn_7100955564(UnkMode_l955564* self, s32* state, ActionInsertRequest* out) {
    UnkOwner_l955564* owner = self->owner;
    if (owner && owner->ai) {
        UnkMovement_l955564* movement = owner->movement;
        UnkAnimationComponent* animation = owner->animation;
        void* ready = owner->ai->field_0x1610;
        if (movement && animation && ready) {
            if (movement->speed == 0.0f) {
                TakeIdle(self, movement, out);
                *state = 1;
            } else {
                s32 next;
                if (!IsWalking(owner, movement)) {
                    TakeIdle(self, movement, out);
                    next = 1;
                } else {
                    Assign(out, fn_7100976944(Track(movement), true));
                    s64 action = out->action;
                    s32 current = *state;
                    if (action == -1 && current != 2 && StartsWalk(self, animation)) {
                        out->action = self->field_0x50.data->Key();
                    } else if (action == -1) {
                        if (self->field_0x50.data != &g_string_pool->empty &&
                            fn_710117ae38(animation, self->field_0x50.data->Key(), false))
                            out->action = self->field_0x50.data->Key();
                        else
                            out->action = self->field_0x48.data->Key();
                    }
                    next = 2;
                }
                *state = next;
            }
        }
    }
    FillDefault(self, out);
}

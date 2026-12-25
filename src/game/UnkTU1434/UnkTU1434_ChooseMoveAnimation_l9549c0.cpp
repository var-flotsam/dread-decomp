// Unit 1434: picks the owner's locomotion animation (idle, walk, turn or stop)
// from how it moves and which animation plays, and writes its key and the new state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::StringPoolEntry;

// One animation name of the set: a pooled string id.
struct UnkAnimName_l9549c0 {
    StringPoolEntry* data;

    bool IsSet() const { return data != &g_string_pool->empty; }
    u64 Key() const { return data->Key(); }
    // Whether the component has an animation of this name.
    bool IsIn(UnkAnimationComponent* animation) const {
        return IsSet() && fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                        reinterpret_cast<void*>(Key())) != nullptr;
    }
    // Whether the component plays it.
    bool IsPlaying(UnkAnimationComponent* animation) const {
        return IsSet() && fn_710117ae38(animation, Key(), false);
    }
};

// The names. The arrays are by state, from 2: forward, backward, turning one way, turning the other.
struct UnkAnimSet_l9549c0 {
    UnkAnimName_l9549c0 idle;      // 0x0
    UnkAnimName_l9549c0 loop[4];   // 0x8
    UnkAnimName_l9549c0 start[4];  // 0x28
    UnkAnimName_l9549c0 stop[4];   // 0x48
};

struct UnkAnimSource_l9549c0;

struct UnkAnimData_l9549c0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual UnkAnimSet_l9549c0* GetSet(UnkAnimSource_l9549c0* owner);
    u8 pad_0x8[0x128 - 0x8];
    u32 field_0x128;
    f32 turn_left_angle;   // 0x12c
    f32 turn_right_angle;  // 0x130
};

struct UnkMovement_l9549c0 {
    u8 pad_0x0[0x40];
    f32 forward_x;  // 0x40
    f32 forward_y;
    f32 forward_z;
    u8 pad_0x4c[0x58 - 0x4c];
    f32 target_x;  // 0x58
    f32 target_y;
    f32 target_z;
    u8 pad_0x64[0x7c - 0x64];
    f32 speed;  // 0x7c
};

struct UnkOwnerSub_l9549c0 {
    u8 pad_0x0[0x1610];
    void* field_0x1610;
};

struct UnkAnimSource_l9549c0 {
    u8 pad_0x0[0x218];
    UnkMovement_l9549c0* movement;       // 0x218
    UnkAnimationComponent* animation;    // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkOwnerSub_l9549c0* field_0x240;
};

struct UnkFrames_l9549c0 {
    u32 count;
    u32 field_0x4;
};

struct UnkAnimRequest_l9549c0 {
    u64 key;  // -1: none yet
    s64 field_0x8;
    UnkFrames_l9549c0 frames;  // 0x10
};

struct UnkSelf_l9549c0 {
    u8 pad_0x0[0x30];
    UnkAnimSource_l9549c0* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkAnimData_l9549c0* data;  // 0x40
};

// Whether a speed is within a dead zone around zero.
static inline bool IsStill(f32 speed) {
    return speed - 0.001f <= 0.0f && speed + 0.001f >= 0.0f;
}

// Asks for a move's animation: its start when the move begins and the loop is not already playing, else the
// start while it still plays, then the loop.
static inline void Move(const UnkAnimSet_l9549c0* set, UnkAnimationComponent* animation, s32* state, u64& key,
                        s32 move) {
    const s32 i = move - 2;
    if (*state != move && set->start[i].IsIn(animation) && !fn_710117ae38(animation, set->loop[i].Key(), false))
        key = set->start[i].Key();
    else if (set->start[i].IsPlaying(animation))
        key = set->start[i].Key();
    else
        key = set->loop[i].Key();
    *state = move;
}

static inline bool CanMove(s32 has_sub, const UnkMovement_l9549c0* movement, const UnkAnimationComponent* animation) {
    return has_sub && movement && animation;
}

static inline UnkFrames_l9549c0 MakeFrames(u32 count) { return {count, 1}; }

void fn_71009549c0(UnkSelf_l9549c0* self, s32* state, UnkAnimRequest_l9549c0* request) {
    UnkAnimSource_l9549c0* owner = self->owner;
    void* sub = nullptr;
    UnkAnimationComponent* animation = nullptr;
    UnkMovement_l9549c0* movement = nullptr;
    s32 has_sub = 0;
    if (owner) {
        movement = owner->movement;
        animation = owner->animation;
        if (owner->field_0x240) {
            sub = owner->field_0x240->field_0x1610;
            has_sub = 1;
        }
    }
    UnkAnimSet_l9549c0* set = self->data->GetSet(owner);
    if (sub && CanMove(has_sub, movement, animation)) {
        switch (*state) {
        case 0:
            request->key = set->idle.Key();
            *state = 1;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6: {
            const f32 speed = movement->speed;
            const f32 forward_x = movement->forward_x;
            const f32 forward_y = movement->forward_y;
            const f32 forward_z = movement->forward_z;
            const f32 target_x = movement->target_x;
            const f32 target_y = movement->target_y;
            const f32 target_z = movement->target_z;
            if (IsStill(speed) || fn_71010cab0c(movement)) {
                // Standing: the stop of the move just ended, if there is one, else idle.
                bool idle = true;
                if (*state != 1) {
                    if (*state == 2 && set->stop[0].IsIn(animation)) {
                        request->key = set->stop[0].Key();
                        idle = false;
                    } else if (*state == 3 && set->stop[1].IsIn(animation)) {
                        request->key = set->stop[1].Key();
                        idle = false;
                    } else if (*state == 4 && set->stop[2].IsIn(animation)) {
                        request->key = set->stop[2].Key();
                        idle = false;
                    } else if (*state == 5 && set->stop[3].IsIn(animation)) {
                        request->key = set->stop[3].Key();
                        idle = false;
                    }
                }
                if (set->stop[0].IsPlaying(animation))
                    request->key = set->stop[0].Key();
                else if (set->stop[1].IsPlaying(animation))
                    request->key = set->stop[1].Key();
                else if (set->stop[2].IsPlaying(animation))
                    request->key = set->stop[2].Key();
                else if (set->stop[3].IsPlaying(animation))
                    request->key = set->stop[3].Key();
                else if (idle)
                    request->key = set->idle.Key();
                *state = 1;
            } else {
                const f32 dot = forward_x * target_x + forward_y * target_y + forward_z * target_z;
                const f32 angle = acosf(dot);
                const f32 cross = forward_x * target_y - forward_y * target_x;
                if (set->loop[2].IsSet() && angle > self->data->turn_left_angle &&
                    ((target_x < 0.0f && cross > 0.0f) || (target_x > 0.0f && cross < 0.0f))) {
                    Move(set, animation, state, request->key, 4);
                } else if (set->loop[3].IsSet() && angle > self->data->turn_right_angle &&
                           ((target_x < 0.0f && cross < 0.0f) || (target_x > 0.0f && cross > 0.0f))) {
                    Move(set, animation, state, request->key, 5);
                } else if (dot < 0.0f) {
                    Move(set, animation, state, request->key, 3);
                } else {
                    Move(set, animation, state, request->key, 2);
                }
            }
            request->frames = MakeFrames(self->data->field_0x128);
            request->field_0x8 = -1;
            break;
        }
        }
    }
    if (request->key == static_cast<u64>(-1))
        request->key = self->data->GetSet(self->owner)->idle.Key();
}

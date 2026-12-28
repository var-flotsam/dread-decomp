// CBatalloonAIComponent unit: a batalloon that closes in on its target turns back once the limit it flies towards
// is far enough away (or always, by its limits kind); otherwise a full-speed request that is due is sent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkBatalloonAIComponent.h"
#include "game/UnkFollowPathRequest.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;

// A navigation state: its kind, and a virtual that stops it at a point.
struct UnkState_l3ddeec {
    void** vtable;
    u8 pad_0x8[0x8];
    s32 kind;  // 0x10

    void Stop(const Vector3& at) {
        reinterpret_cast<void (*)(UnkState_l3ddeec*, const Vector3*)>(vtable[0x60 / 8])(this, &at);
    }
};

struct UnkStateSlot_l3ddeec {
    u8 pad_0x0[0x10];
    UnkState_l3ddeec* state;  // 0x10
};

struct UnkStateList_l3ddeec {
    UnkStateSlot_l3ddeec* current;
    u8 pad_0x8[0x8];
    void* field_0x10;
};

// The owner's navigation (+0x298).
struct UnkNavigation_l3ddeec {
    u8 pad_0x0[0xb0];
    UnkStateList_l3ddeec* states;  // 0xb0

    UnkState_l3ddeec* State() const {
        UnkStateSlot_l3ddeec* slot = states->current;
        return slot ? slot->state : nullptr;
    }
};

struct UnkMovement_l3ddeec {
    void** vtable;

    Vector3 Facing() { return reinterpret_cast<Vector3 (*)(UnkMovement_l3ddeec*)>(vtable[0x370 / 8])(this); }
    void vf_0x340(u32 mode) {
        reinterpret_cast<void (*)(UnkMovement_l3ddeec*, u32)>(vtable[0x340 / 8])(this, mode);
    }
};

inline Vector3 Position_l3ddeec(const UnkBatalloonOwner_l3de5f4* owner) {
    return Vector3(owner->x, owner->y, owner->z);
}
inline Vector3 Position_l3ddeec(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline f32 Dot_l3ddeec(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vector3 Difference_l3ddeec(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline f32 LengthSq_l3ddeec(const Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline Vector3 Normalized_l3ddeec(const Vector3& v) {
    f32 scale = 1.0f / (sqrtf(LengthSq_l3ddeec(v)) + 0.0001f);
    return Vector3(v.x * scale, v.y * scale, v.z * scale);
}

// The owner's navigation state, if any.
static inline UnkState_l3ddeec* GetState(const UnkBatalloonOwner_l3de5f4* owner) {
    UnkNavigation_l3ddeec* navigation = reinterpret_cast<UnkNavigation_l3ddeec*>(owner->states);
    if (!navigation)
        return nullptr;
    return navigation->State();
}

// Whether the owner's navigation follows a path.
static inline bool IsFollowing(const UnkBatalloonOwner_l3de5f4* owner) {
    UnkState_l3ddeec* state = GetState(owner);
    return state && state->kind == 2 &&
           reinterpret_cast<UnkNavigation_l3ddeec*>(owner->states)->states->field_0x10;
}

// Whether `to` is within 250 of `from` and ahead of it.
inline bool IsClosingIn_l3ddeec(const Vector3& from, const Vector3& to, const Vector3& facing) {
    Vector3 difference = Difference_l3ddeec(to, from);
    bool far = LengthSq_l3ddeec(difference) > 62500.0f;
    bool behind = Dot_l3ddeec(difference, facing) < 0.001f;
    return !(far || behind);
}

void fn_71003ddeec(UnkBatalloonAIComponent* self) {
    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    UnkBatalloonOwner_l3de5f4* owner = self->owner;
    auto* movement = static_cast<UnkMovement_l3ddeec*>(reinterpret_cast<const UnkActor*>(owner)->field_0x218);
    UnkNavigation_l3ddeec* navigation = reinterpret_cast<UnkNavigation_l3ddeec*>(owner->states);
    UnkState_l3ddeec* state = GetState(owner);
    if (!target)
        return;
    if (!self->owner->movementHolder || !state)
        return;
    if (!self->owner->states || !self->params)
        return;

    bool following = IsFollowing(owner) && self->field_0x121e;
    Vector3 target_position = Position_l3ddeec(target);
    Vector3 position = Position_l3ddeec(owner);
    Vector3 facing = movement->Facing();
    bool turn_back = false;
    if (following && IsClosingIn_l3ddeec(position, target_position, facing)) {
        f32 distance = -1.0f;  // the squared distance to the limit that lies ahead, negative when none matters
        bool may_turn = !fn_71010cab0c(movement);
        if (may_turn) {
            switch (self->field_0x13b8) {
            case 1:
                return;
            case 2: {
                Vector3 min(0.0f, 0.0f, 0.0f);
                Vector3 max(0.0f, 0.0f, 0.0f);
                u32 kind = 2;
                if (!fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self),
                                   reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                                   reinterpret_cast<UnkBigFistLimit_ovb0050*>(&min),
                                   reinterpret_cast<UnkBigFistLimit_ovb0050*>(&max)))
                    return;
                Vector3 to_min = Normalized_l3ddeec(Difference_l3ddeec(min, Position_l3ddeec(self->owner)));
                Vector3 to_max = Normalized_l3ddeec(Difference_l3ddeec(max, Position_l3ddeec(self->owner)));
                f32 towards_min = Dot_l3ddeec(to_min, facing);
                f32 towards_max = Dot_l3ddeec(facing, to_max);
                if (towards_min > towards_max)
                    distance = LengthSq_l3ddeec(Difference_l3ddeec(max, Position_l3ddeec(self->owner)));
                else
                    distance = LengthSq_l3ddeec(Difference_l3ddeec(min, Position_l3ddeec(self->owner)));
                break;
            }
            case 3:
                turn_back = true;
                break;
            }
        }
        if (may_turn && distance > -0.001f) {
            if (!(distance > 22500.0f))
                return;
            turn_back = true;
        }
    }

    if (turn_back) {
        movement->vf_0x340(0);
        UnkFollowPathRequest request;
        request.kind = 2;
        request.direction.Set(Vector3(-facing.x, -facing.y, -facing.z));
        fn_71006f4b0c(navigation, &request, 0);
        state->Stop(Vector3(0.0f, 0.0f, 0.0f));
    } else if (self->field_0x146d8) {
        UnkFollowPathRequest request;
        request.kind = 2;
        request.speed.Set(1.0f);
        fn_71006f4b0c(navigation, &request, 0);
        self->field_0x146d8 = false;
    }
}

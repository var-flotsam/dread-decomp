// behaviortree::CInPathPatrolAction's unit: the node's update. Counts down the pause timer or the wait and, when
// one runs out, plays the patrol animation and picks the next pause or wait at random between two blackboard
// values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CInPathPatrolAction.h"
#include "types.h"

extern "C" int rand();

using base::global::CStrId;

struct UnkSelf;
struct UnkHandler_38d520;

// An animation key: the hash of a name.
struct UnkAnimKey_l38ce9c {
    u64 hash;
    explicit UnkAnimKey_l38ce9c(const CStrId& name) : hash(name.data->Key()) {}
};

// Play flags, passed by value.
struct UnkPlayFlags_l38c8c0 {
    u32 value;
    explicit UnkPlayFlags_l38c8c0(u32 v) : value(v) {}
    UnkPlayFlags_l38c8c0(const UnkPlayFlags_l38c8c0& other) : value(other.value) {}
};

struct UnkPatrolAI_l38c8c0;

struct UnkPatrolAIVtable_l38c8c0 {
    void* pad_0x0[0x310 / 8];
    bool (*CanRest)(UnkPatrolAI_l38c8c0* self);    // 0x310
    bool (*CanResume)(UnkPatrolAI_l38c8c0* self);  // 0x318
    bool (*IsBlocked)(UnkPatrolAI_l38c8c0* self);  // 0x320
};

struct UnkPatrolAI_l38c8c0 {
    UnkPatrolAIVtable_l38c8c0* vtable;

    // Plays `anim` from its start.
    bool Play(const CStrId* anim, const UnkAnimKey_l38ce9c& key, UnkPlayFlags_l38c8c0 flags) {
        return fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(this), anim, &key,
                             reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
    }
};

struct UnkPatrolOwner_l38c8c0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

static inline bool IsAbout_l38c8c0(f32 v, f32 target) {
    return v - 0.001f <= target && v + 0.001f >= target;
}

// A random value between two (both positive, or both -1); -1 otherwise.
static inline f32 RandomBetween_l38c8c0(f32 min, f32 max) {
    if ((min > 0.0f && max > 0.0f) || (IsAbout_l38c8c0(min, -1.0f) && IsAbout_l38c8c0(max, -1.0f))) {
        f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
        return min + (max - min) * r;
    }
    return -1.0f;
}

struct UnkInPathPatrol_l38c8c0 {
    u8 pad_0x0[0x18];
    UnkPatrolOwner_l38c8c0* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l38c8c0* ai;  // 0x30
    u8 pad_0x38[0x30];
    CStrId rest_anim;     // 0x68
    CStrId resume_anim;   // 0x70
    CStrId min_wait;      // 0x78
    CStrId max_wait;      // 0x80
    CStrId min_pause;     // 0x88
    CStrId max_pause;     // 0x90
    u8 pad_0x98[0x2];
    bool active;          // 0x9a
    u8 pad_0x9b;
    f32 wait;             // 0x9c
    f32 timer;            // 0xa0
    bool dirty;           // 0xa4

    // A wait picked between its two blackboard values.
    f32 PickWait() {
        f32 min = -2.0f;
        fn_7100394e2c(reinterpret_cast<UnkSelf*>(this), &min_wait, &min);
        f32 max = -2.0f;
        fn_7100394e2c(reinterpret_cast<UnkSelf*>(this), &max_wait, &max);
        return RandomBetween_l38c8c0(min, max);
    }

    // A pause picked between its two blackboard values.
    f32 PickPause() {
        f32 min = -2.0f;
        fn_7100394e2c(reinterpret_cast<UnkSelf*>(this), &min_pause, &min);
        f32 max = -2.0f;
        fn_7100394e2c(reinterpret_cast<UnkSelf*>(this), &max_pause, &max);
        return RandomBetween_l38c8c0(min, max);
    }
};

void fn_710038c8c0(UnkInPathPatrol_l38c8c0* self, f32 dt) {
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && !fn_710117b348(animation, fn_7100c219b8()))
        fn_710038cd5c(reinterpret_cast<UnkHandler_38d520*>(self));
    if (!self->active || self->dirty)
        return;
    if (self->timer > -0.001f) {
        self->timer -= dt;
        if (!(self->timer < 0.001f))
            return;
        if (self->ai->vtable->CanResume(self->ai) && self->ai->Play(&self->resume_anim,
                                                              UnkAnimKey_l38ce9c(GameManagerIdTable().field_0x10c0),
                                                              UnkPlayFlags_l38c8c0(0))) {
            self->dirty = true;
            return;
        }
        self->timer = 0.001f;
    } else if (self->wait > -0.001f) {
        self->wait -= dt;
        if (!(self->wait < 0.001f))
            return;
        if (self->ai->vtable->CanRest(self->ai)) {
            if (self->ai->Play(&self->rest_anim, UnkAnimKey_l38ce9c(GameManagerIdTable().field_0x10c0),
                               UnkPlayFlags_l38c8c0(0)))
                self->timer = self->PickPause();
        } else if (self->ai->vtable->IsBlocked(self->ai)) {
            self->wait = 0.001f;
        } else {
            self->wait = self->PickWait();
        }
    }
}

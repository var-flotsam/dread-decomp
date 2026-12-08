// behaviortree::CInPathPatrolAction's unit: the node's update. Counts down the pause timer (+0xa0) or the
// wait (+0x9c) and, when one runs out, plays the patrol animation and picks the next pause or wait at
// random between two blackboard values. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

extern "C" int rand();

using base::global::CStrId;

struct UnkSelf;
struct UnkHandler_38d520;
void fn_710038cd5c(UnkHandler_38d520* self);

struct UnkPatrolAI_l38c8c0;

struct UnkPatrolAIVtable_l38c8c0 {
    void* pad_0x0[0x310 / 8];
    bool (*CanRest)(UnkPatrolAI_l38c8c0* self);    // 0x310
    bool (*CanResume)(UnkPatrolAI_l38c8c0* self);  // 0x318
    bool (*IsBlocked)(UnkPatrolAI_l38c8c0* self);  // 0x320
};

struct UnkPatrolAI_l38c8c0 {
    UnkPatrolAIVtable_l38c8c0* vtable;

    // Plays `anim` from its start, with the table's default key.
    bool Play(const CStrId* anim) {
        const CStrId& slot = *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x1000[0xc0]);
        u64 key = slot.data->Key();
        u32 flags = 0;
        return fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(this), anim,
                             reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                             reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
    }
};

struct UnkPatrolOwner_l38c8c0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

static inline f32 RandomUnit() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline bool IsAbout(f32 v, f32 target) {
    return v - 0.001f <= target && v + 0.001f >= target;
}

struct UnkInPathPatrol_l38c8c0 {
    u8 pad_0x0[0x18];
    UnkPatrolOwner_l38c8c0* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l38c8c0* ai;  // 0x30
    u8 pad_0x38[0x30];
    CStrId rest_anim;          // 0x68
    CStrId resume_anim;        // 0x70
    u8 min_wait[0x8];          // 0x78, a string id
    u8 max_wait[0x8];          // 0x80, a string id
    u8 min_pause[0x8];         // 0x88, a string id
    u8 max_pause[0x8];         // 0x90, a string id
    u8 pad_0x98[0x2];
    bool active;               // 0x9a
    u8 pad_0x9b;
    f32 wait;                  // 0x9c
    f32 timer;                 // 0xa0
    bool dirty;                // 0xa4

    f32 PickBetween(u8* min_property, u8* max_property) {
        f32 lo = -2.0f;
        fn_7100394e2c(reinterpret_cast<UnkSelf*>(this), min_property, &lo);
        f32 hi = -2.0f;
        fn_7100394e2c(reinterpret_cast<UnkSelf*>(this), max_property, &hi);
        f32 min = lo;
        f32 max = hi;
        f32 value;
        if ((min > 0.0f && max > 0.0f) || (IsAbout(min, -1.0f) && IsAbout(max, -1.0f))) {
            f32 r = RandomUnit();
            value = min + (max - min) * r;
        } else {
            value = -1.0f;
        }
        return value;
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
        if (self->ai->vtable->CanResume(self->ai) && self->ai->Play(&self->resume_anim)) {
            self->dirty = true;
            return;
        }
        self->timer = 0.001f;
    } else if (self->wait > -0.001f) {
        self->wait -= dt;
        if (!(self->wait < 0.001f))
            return;
        if (self->ai->vtable->CanRest(self->ai)) {
            if (self->ai->Play(&self->rest_anim))
                self->timer = self->PickBetween(self->min_pause, self->max_pause);
        } else if (self->ai->vtable->IsBlocked(self->ai)) {
            self->wait = 0.001f;
        } else {
            self->wait = self->PickBetween(self->min_wait, self->max_wait);
        }
    }
}

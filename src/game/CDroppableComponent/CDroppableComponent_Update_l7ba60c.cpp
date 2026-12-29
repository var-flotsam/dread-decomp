// build-flags: debug-info
// CDroppableComponent unit (tools/tu_map.py unit 1216): its update. Ages the drop, destroys it when it has
// been resting too long, and while the player is around either collects it (close enough) or pulls it
// toward the player with a speed that grows as it gets closer, or lets it drift and slow down; the drop's
// loop sound follows its speed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/snd/CSoundSystem.h"
#include "game/CActorComponent.h"
#include "game/CComponent.h"
#include "game/CDroppableComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game/UnkVec3Bits.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::math::Vector3;

struct UnkDropHolder_l7ba60c {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkDropPlayerItem_l7ba60c {
    u8 pad_0x0[0x170];
    f32 field_0x170;
    f32 field_0x174;
    u8 pad_0x178[4];
    f32 field_0x17c;
    bool field_0x180;
    bool field_0x181;
    u8 pad_0x182[6];
    bool field_0x188;
};

struct UnkDropTunables_l7ba60c {
    u8 pad_0x0[0x24];
    f32 field_0x24;
    f32 field_0x28;
};

struct UnkDroppable_l7ba60c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[8];
    f32 limit;  // 0x40
    f32 age;    // 0x44
    f32 resting;  // 0x48
    bool field_0x4c;
    u8 pad_0x4d[3];
    f32 speed;  // 0x50
    Vector3 dir;  // 0x54
    bool fleeing;  // 0x60
    u8 pad_0x61[3];
    Vector3 fleeDir;  // 0x64
    f32 fleeSpeed;  // 0x70
    u8 pad_0x74[4];
    base::snd::SoundHandle sound;  // 0x78
    u8 field_0x88[0x18];  // what the loop sound is played with
    UnkDropHolder_l7ba60c* holder;  // 0xa0

    Vector3 Velocity() const { return dir * speed; }
    bool vf_0x178(const base::math::Vector3* from, const base::math::Vector3* to) {
        return reinterpret_cast<bool (*)(UnkDroppable_l7ba60c*, const base::math::Vector3*, const base::math::Vector3*)>(vtable[0x178 / 8])(
            this, from, to);
    }
};

void fn_71009ce294(void* target, UnkPlayer* player);
extern UnkDropTunables_l7ba60c g_tunable_droppable;

// Where an actor is.
static inline Vector3 Position_l7ba60c(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}
inline f32 Clamp_l7ba60c(const f32& value, const f32& low, const f32& high) {
    return value <= low ? low : (value >= high ? high : value);
}
static inline bool IsAvailable_l7ba60c(const UnkDropHolder_l7ba60c* holder) {
    if (holder)
        return fn_710024fbc8(holder->target);
    return fn_710024fbc8(nullptr);
}

// The speed as the sound's volume takes it.
static inline void PlaySpeed_l7ba60c(UnkDroppable_l7ba60c* self, f32 low) {
    if (UnkSound* sound = self->sound.Get()) {
        fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(sound), self->speed / 1700.0f, false, 0.2f);
        fn_7100105da8(reinterpret_cast<UnkInterp_7100105d34*>(self->sound.Get()),
                      Clamp_l7ba60c(self->speed / 1700.0f + 1.0f, low, 2.0f), 0.2f);
    }
}

// Fades the loop sound out and lets go of it.
static inline void StopSound_l7ba60c(UnkDroppable_l7ba60c* self) {
    if (self->sound.Get()) {
        fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(self->owner), &self->sound, 0.0f, 0.0f);
        self->sound = g_unk_7108b6c460;
    }
}

// Moves the owner to `next`; a hit flips field_0x4c.
static inline void MoveTo_l7ba60c(UnkDroppable_l7ba60c* self, const Vector3* from, const Vector3* next) {
    self->owner->vf_0xd0(next, true);
    if (self->vf_0x178(from, next))
        self->field_0x4c = !self->field_0x4c;
}

// A sum, worked out from z to x.
inline Vector3 Add_l7ba60c(const Vector3& a, const Vector3& b) {
    f32 z = a.z + b.z;
    f32 y = a.y + b.y;
    f32 x = a.x + b.x;
    return Vector3(x, y, z);
}

void fn_71007ba60c(UnkDroppable_l7ba60c* self, f32 dt) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    self->age += dt;
    bool blocked = fn_7100d7bea0(self->owner, 0);
    if (self->limit > 0.0f && self->age > self->limit && !blocked)
        self->resting += dt;
    if (blocked) {
        self->resting = 0.0f;
    } else if (self->resting > 3.0f) {
        fn_7100232c68(self->owner);
        return;
    }

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player || !IsAvailable_l7ba60c(self->holder))
        return;

    auto* item = static_cast<UnkDropPlayerItem_l7ba60c*>(fn_71007bad34(player));
    const Vector3 to = Position_l7ba60c(reinterpret_cast<const UnkActor*>(player));
    const UnkVec3Bits place = UnkVec3Bits::CopyBits(self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64);
    const Vector3& from = reinterpret_cast<const Vector3&>(place);
    const Vector3 d = to - from;
    const f32 distance_sq = d.x * d.x + d.y * d.y + d.z * d.z;
    const bool close = !item->field_0x180 && distance_sq < 40000.0f;
    if (item ? item->field_0x180 || distance_sq < 40000.0f : close) {
        const f32 distance = sqrtf(distance_sq);
        const f32 near_sq = Clamp_l7ba60c(distance_sq, 0.0f, 1690000.0f);
        if (near_sq < 2500.0f) {
            // Close enough: the drop is collected.
            if (self->holder && self->holder->target)
                fn_71009ce294(self->holder->target, player);
            StopSound_l7ba60c(self);
            fn_7100232c68(self->owner);
            return;
        }
        const f32 inv = 1.0f / (distance + 0.0001f);
        const Vector3 n = d * inv;
        const f32 pull = (1691000.0f - near_sq) / 1690000.0f * 1700.0f * Clamp_l7ba60c(self->age, 0.0f, 1.0f);
        f32 speed = 0.0f;
        if (close) {
            self->speed /= 0.85f;
            speed = Clamp_l7ba60c(self->speed + 100.0f, 0.0f, pull);
        } else if (!item->field_0x181 && !item->field_0x188) {
            const f32 span = item->field_0x174 - item->field_0x170;
            f32 part = 0.0f;
            if (span > 0.0f)
                part = Clamp_l7ba60c((item->field_0x17c - item->field_0x170) / span, 0.0f, 1.0f);
            speed = pull * part;
        }
        const Vector3 next = n * speed * dt + from;
        MoveTo_l7ba60c(self, &from, &next);
        if (!self->sound.Get())
            self->sound = fn_7100d7c45c(reinterpret_cast<UnkEntityWithSound*>(self->owner), &self->field_0x88, nullptr, 0);
        PlaySpeed_l7ba60c(self, 0.0f);
        self->speed = speed;
        self->dir = n;
        return;
    }

    if (self->fleeing) {
        const f32 step = Clamp_l7ba60c(self->fleeSpeed * g_tunable_droppable.field_0x24, 0.0f, g_tunable_droppable.field_0x28) * dt;
        self->fleeSpeed -= step;
        const Vector3 next = Add_l7ba60c(self->fleeDir * step, from);
        self->owner->vf_0xd0(&next, true);
        if (self->fleeSpeed < 5.0f)
            self->fleeing = false;
    } else if (self->speed > 0.0f) {
        if (!self->field_0x4c)
            self->speed *= 0.85f;
        const Vector3 next = self->dir * self->speed * dt + from;
        MoveTo_l7ba60c(self, &from, &next);
        PlaySpeed_l7ba60c(self, 0.05f);
    } else {
        StopSound_l7ba60c(self);
    }
}

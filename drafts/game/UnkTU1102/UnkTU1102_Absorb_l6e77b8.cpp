// Unit 1102 (hint CXParasiteAIComponent): state 7 of the X parasite, its flight into the target. For three
// quarters of a second it moves the owner to the point the dropped-item manager gives, shrinks its model, starts
// the timelines of the current binding on both actors, and turns or fades the model by the distance left. Names
// and layouts are placeholders.
#include <math.h>

#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkSlots.h"
#include "game/UnkTU127.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2562.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXParasiteAI.h"
#include "types.h"

void fn_71006eac5c(char*);
// Where the manager's items fly to.
base::math::Vector3 fn_7100e2d7a0(void* manager);

// The timelines that keep the target's own one from starting.
extern const u64 g_unk_710164a850;
extern const u64 g_unk_710164a858;
extern const u64 g_unk_710164a860;
extern const u64 g_unk_710164a868;
extern const u64 g_unk_710164a870;

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_717270b908;  // the flight's angle

// The action an animation component plays.
struct UnkXParasiteAction_l6e77b8 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

// The owner's animation component (the actor's +0x220), as far as this source reaches.
struct UnkXParasiteAnimation_l6e77b8 {
    u8 pad_0x0[0x80];
    PropertyBag properties;  // 0x80
    u8 pad_0x108[0x1b0];
    UnkXParasiteAction_l6e77b8* action;  // 0x2b8
};
static_assert(__builtin_offsetof(UnkXParasiteAnimation_l6e77b8, action) == 0x2b8, "layout");

// The time since the state began.
static inline const f32& StateTime(const UnkXParasiteAI* self) { return reinterpret_cast<const f32&>(self->field_0x146fc); }

static inline void* DroppedItemManager() {
    void* manager = g_unk_71726eb3e8;
    if (!manager) {
        manager = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(manager);
        g_unk_71726eb3e8 = manager;
    }
    return manager;
}

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (!(v >= hi) ? v : hi);
}

static inline base::math::Vector3 Scaled(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

static inline base::math::Vector3 Sum(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline base::math::Vector3 Lerp(const base::math::Vector3& a, const base::math::Vector3& b, f32 t) {
    if (t >= 1.0f)
        return b;
    base::math::Vector3 kept = Scaled(1.0f - t, a);
    return Sum(Scaled(t, b), kept);
}

static inline f32 Lerp(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    f32 rest = (1.0f - t) * a;
    return t * b + rest;
}

static inline base::math::Vector3 Difference(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline f32 Square(f32 v) { return v * v; }

static inline f32 DistanceSquared(base::math::Vector3 a, const base::math::Vector3& b) {
    return Square(a.x - b.x) + Square(a.y - b.y) + Square(a.z - b.z);
}

static inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline void Normalize(base::math::Vector3& v) {
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x = v.x * inv;
    v.y = v.y * inv;
    v.z = v.z * inv;
}

static inline void PlayTimeline(UnkTimelineComponent* timeline, const u64& id) {
    u32 layers = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, &id, &layers, false, -1.0f);
}

static inline bool Plays(UnkTimelineComponent* timeline, const u64& id) { return fn_7100a2be94(timeline, &id); }

void fn_71006e77b8(UnkXParasiteAI* self) {
    if (StateTime(self) > 0.75f) {
        fn_71006eac5c(reinterpret_cast<char*>(self));
        return;
    }

    base::math::Vector3 target = fn_7100e2d7a0(DroppedItemManager());
    f32 moved = Clamp(StateTime(self) / 0.65f, 0.0f, 1.0f);
    UnkActor* owner = self->owner;
    base::math::Vector3 pos = Lerp(Position(owner), target, moved);
    owner->vf_0xd0(&pos, true);

    UnkXParasiteShape* shape = nullptr;
    bool visible = false;
    if (UnkXParasiteHolder* holder = ModelHolder(self->owner)) {
        shape = holder->shape;
        if (shape) {
            f32 shrunk = Lerp(1.0f, 0.4f, Clamp((StateTime(self) - 0.3f) / (0.5f - 0.3f), 0.0f, 1.0f));
            base::math::Vector3 scale(shrunk, shrunk, shrunk);
            fn_71001435f0(reinterpret_cast<UnkModel*>(shape), &scale);
            visible = true;
        }
    }

    if (!self->field_0x146ea && StateTime(self) >= 0.3f) {
        self->field_0x146ea = true;
        if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8))
            PlayTimeline(timeline, CurrentBinding(self)->timeline);
        if (UnkActor* prey = fn_7100d7c990(self->owner)) {
            auto* timeline = static_cast<UnkTimelineComponent*>(prey->field_0x2e8);
            if (timeline && !Plays(timeline, g_unk_710164a850) && !Plays(timeline, g_unk_710164a858) &&
                !Plays(timeline, g_unk_710164a860) && !Plays(timeline, g_unk_710164a868) &&
                !Plays(timeline, g_unk_710164a870) && !Plays(timeline, g_unk_710164a870))
                PlayTimeline(timeline, CurrentBinding(self)->prey_timeline);
        }
    }

    if (!(DistanceSquared(pos, target) <= 10000.0f)) {
        // Still far: the animation points along the flight.
        base::math::Vector3 dir = Difference(target, Position(self->owner));
        dir.z = 0.0f;
        Normalize(dir);
        f32 angle = atan2f(dir.y, dir.x) * 180.0f / 3.141592653589793;
        if (auto* animation = static_cast<UnkXParasiteAnimation_l6e77b8*>(self->owner->field_0x220))
            fn_710033187c(&animation->properties, g_unk_717270b908, angle);
    } else {
        if (visible) {
            u64 key = base::global::CName("interior").hash;
            base::color::CColor4F color = {0.0f, 0.0f, 0.0f, 1.0f};
            fn_71001c28f8(shape->slots, key, 3, &color, 1);
        }
        if (auto* animation = static_cast<UnkXParasiteAnimation_l6e77b8*>(self->owner->field_0x220))
            UnkSendAction(animation, animation->action->id, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);
    }
}

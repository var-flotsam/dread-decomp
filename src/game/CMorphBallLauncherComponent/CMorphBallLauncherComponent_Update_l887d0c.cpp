// CMorphBallLauncherComponent's unit (tools/tu_map.py, unit 1343): the per-frame update. While the launch
// timer runs, the launched body (and, when the launcher is activated by hand, the nearest bomb's) is eased from its
// start to the launcher's position, keeping its own z; then a delay timer fires a timeline event, a blend timer
// drives a track value through a named curve, and when the last timer runs out the state machine is asked for state
// 4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU53.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkMorphBallLauncher_ovb0123;
ReflectedObject* CMorphBallLauncherComponent_FindNearestEntity(UnkMorphBallLauncher_ovb0123* self);
f32 fn_71000768a0(f32 f0);
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164aea8;

struct UnkLauncherState_l887d0c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkLauncherMachine_l887d0c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkLauncherState_l887d0c* previous, UnkLauncherState_l887d0c* next);
    virtual void vf_0x28(UnkLauncherState_l887d0c* current, UnkLauncherState_l887d0c* next);
    u64 field_0x8;
    UnkLauncherState_l887d0c* current;
    UnkLauncherState_l887d0c* previous;
    base::UnkCountedArray<UnkLauncherState_l887d0c*, 16> states;
    s32 pending;
    bool busy;
};

// An actor the launcher moves.
struct UnkLauncherActor_l887d0c {
    void** vtable;
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    Vector3 GetPosition() const { return Vector3(x, y, z); }
    void SetPosition(const Vector3& position, bool notify) {
        reinterpret_cast<void (*)(UnkLauncherActor_l887d0c*, const Vector3&, bool)>(vtable[0xd0 / 8])(this, position,
                                                                                                     notify);
    }
};

struct UnkLauncherLink_l887d0c {
    u8 pad_0x0[0x10];
    UnkLauncherActor_l887d0c* actor;  // 0x10
};

struct UnkLauncherSettings_l887d0c {
    u8 pad_0x0[0x5c];
    f32 launch_time;  // 0x5c
    f32 blend_time;   // 0x60
    f32 blend_from;   // 0x64
    f32 blend_to;     // 0x68
    u8 pad_0x6c[0x4];
    base::global::CStrId curve;  // 0x70
};

struct UnkLauncherTrack_l887d0c {
    u8 pad_0x0[0x164];
    f32 value;  // 0x164
    bool set;   // 0x168
};

struct UnkMorphBallLauncher_l887d0c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1d0];
    UnkLauncherMachine_l887d0c machine;  // 0x208
    u8 pad_0x2b8[0x48];
    bool bManualActivation;  // 0x300
    u8 pad_0x301[0x7];
    UnkLauncherSettings_l887d0c* settings;  // 0x308
    UnkLauncherLink_l887d0c* link;          // 0x310
    WeakHandle* target;                     // 0x318
    f32 launch_timer;                       // 0x320
    f32 state_timer;                        // 0x324
    f32 blend_timer;                        // 0x328
    f32 event_timer;                        // 0x32c
    Vector3 body_start;                     // 0x330
    Vector3 target_start;                   // 0x33c
};
static_assert(__builtin_offsetof(UnkMorphBallLauncher_l887d0c, machine) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkLauncherMachine_l887d0c, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkMorphBallLauncher_l887d0c, bManualActivation) == 0x300, "layout");
static_assert(__builtin_offsetof(UnkMorphBallLauncher_l887d0c, target_start) == 0x33c, "layout");

// Asks the machine for state `id`, switching to it now unless the machine is busy.
static inline void RequestState_l887d0c(UnkLauncherMachine_l887d0c* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkLauncherState_l887d0c* current = self->current;
    if (!current || current->id != id) {
        if (UnkLauncherState_l887d0c* next = base::FindState(self->states, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 5);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 5;
}

// The launcher's position with z 0.
static inline Vector3 GroundPosition_l887d0c(const UnkActor* owner) {
    return Vector3(owner->field_0x44, owner->field_0x54, 0.0f);
}

static inline Vector3 Up_l887d0c() {
    return Vector3(0.0f, 0.0f, 1.0f);
}

// From `a` to `b` by `t`, stopping at `b`.
static inline Vector3 Lerp_l887d0c(const Vector3& a, const Vector3& b, f32 t) {
    if (t >= 1.0f)
        return b;
    return a * (1.0f - t) + b * t;
}

void fn_7100887d0c(UnkMorphBallLauncher_l887d0c* self, f32 dt) {
    if (self->launch_timer > 0.0f) {
        self->launch_timer -= dt;
        const f32 t = fn_71000768a0(1.0f - self->launch_timer / self->settings->launch_time);
        const Vector3 body_end = GroundPosition_l887d0c(self->owner) + Up_l887d0c() * self->body_start.z;
        const Vector3 body_position = Lerp_l887d0c(self->body_start, body_end, t);
        self->link->actor->SetPosition(body_position, true);
        if (self->bManualActivation) {
            WeakHandle* target = self->target;
            if (!target || !target->target) {
                ReflectedObject* nearest =
                    CMorphBallLauncherComponent_FindNearestEntity(reinterpret_cast<UnkMorphBallLauncher_ovb0123*>(self));
                self->target_start = reinterpret_cast<const UnkLauncherActor_l887d0c*>(nearest)->GetPosition();
                target = fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(nearest));
                AssignRef(&self->target, target);
            }
            const Vector3 target_end = GroundPosition_l887d0c(self->owner) + Up_l887d0c() * self->target_start.z;
            const Vector3 target_position = Lerp_l887d0c(self->target_start, target_end, t);
            reinterpret_cast<UnkLauncherActor_l887d0c*>(target->target)->SetPosition(target_position, true);
        }
    }

    f32 event_timer = self->event_timer;
    if (event_timer > 0.0f) {
        self->event_timer = event_timer -= dt;
        if (event_timer <= 0.0f) {
            fn_7100d7c828(self->owner, &g_unk_710164aea8, false);
            event_timer = self->event_timer;
        }
    }
    if (event_timer <= 0.0f && self->blend_timer >= 0.0f) {
        self->blend_timer -= dt;
        UnkLauncherSettings_l887d0c* settings = self->settings;
        const f32 ratio = 1.0f - self->blend_timer / settings->blend_time;
        const f32 eased = fn_7100076020(ratio, settings->curve.Text());
        const f32 from = self->settings->blend_from;
        const f32 to = self->settings->blend_to;
        const f32 blend = eased <= 0.0f ? 0.0f : (eased > 1.0f ? 1.0f : eased);
        const f32 value = from + blend * (to - from);
        auto* track = reinterpret_cast<UnkLauncherTrack_l887d0c*>(
            CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, 0x71b15e29dc542a11));
        track->value = value;
        track->set = true;
    }

    self->state_timer -= dt;
    if (self->state_timer <= 0.0f)
        RequestState_l887d0c(&self->machine, 4);
}

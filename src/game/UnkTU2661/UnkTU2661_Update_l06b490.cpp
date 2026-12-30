// build-flags: debug-info
// Unit 2661 (CCutscene::CTunableCutscene): the step of a playing cutscene: starts or ends it when its last frame
// is reached, moves it on by the time step, steps its actors, puts the sound listener between the camera and
// what it looks at, steps the positional sounds and the camera, and ends a skipped cutscene once its delay has
// run out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2661.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCutscene/CTunableCutscene.h"
#include "reflected/CPositionalSoundComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkPlayer_l197e90;
struct UnkCutscene_l0694f4;
struct UnkCutscene_l06a57c;
struct UnkSampler_71001b46ec;
struct UnkTunable;
struct UnkModelUpdater_l1729b4;

extern UnkTunable g_tunable_cutscene;

void fn_71001b46ec(UnkSampler_71001b46ec* self, u32 index, base::math::Vector3* position, base::math::Vector3* direction, f32* a,
                   f32* b, f32 t);
void fn_7100d7b1c0(void* entity, bool flag, f32 dt);
void fn_71010694f4(UnkCutscene_l0694f4* self);
char* fn_710114bbb8();
void fn_71011729b4(UnkModelUpdater_l1729b4* self, f32 dt, bool changed);

// An object stepped through its slots 0x98 and 0xa8.
struct UnkStepped_l06b490 {
    void** vtable;

    void Update(f32 dt) { reinterpret_cast<void (*)(UnkStepped_l06b490*, f32)>(vtable[0x98 / 8])(this, dt); }
    void LateUpdate(f32 dt) { reinterpret_cast<void (*)(UnkStepped_l06b490*, f32)>(vtable[0xa8 / 8])(this, dt); }
};

struct UnkActor_l06b490 {
    u8 pad_0x0[0x220];
    UnkStepped_l06b490* animation;  // 0x220
    UnkStepped_l06b490* model;      // 0x228
};

struct UnkActorSlot_l06b490 {
    u8 pad_0x0[8];
    bool steps_game_actor;  // 0x8
    u8 pad_0x9[0xf];
    UnkActor_l06b490* actor;       // 0x18
    UnkActor_l06b490* game_actor;  // 0x20
    u8 pad_0x28[8];
};
static_assert(sizeof(UnkActorSlot_l06b490) == 0x30, "layout");

struct UnkCameraTrack_l06b490 {
    u8 pad_0x0[0x18];
    u8 sampler[1];  // 0x18, an UnkSampler_71001b46ec
};

// What the cutscene's camera is moved by.
struct UnkCameraController_l06b490 {
    u8 pad_0x0[0x38];
    Vector3 position;  // 0x38
    u8 pad_0x44[0x2a8 - 0x44];
    UnkCameraTrack_l06b490* track;  // 0x2a8
    u8 pad_0x2b0[0x2c4 - 0x2b0];
    f32 track_time;  // 0x2c4
    f32 time;        // 0x2c8
    u8 pad_0x2cc[0x494 - 0x2cc];
    u32 track_index;  // 0x494
    u8 pad_0x498[0x4a8 - 0x498];
    Vector3 origin;  // 0x4a8
    u8 pad_0x4b4[0x4cc - 0x4b4];
    Vector3 target;  // 0x4cc
};
static_assert(__builtin_offsetof(UnkCameraController_l06b490, target) == 0x4cc, "layout");

struct UnkCamera_l06b490 {
    u8 pad_0x0[0xe4];
    f32 field_0xe4;
    f32 field_0xe8;
};

struct UnkFrameTimer_l06b490 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

struct UnkCutscene_l06b490 {
    u8 pad_0x0[0x118];
    f32 frame_time;  // 0x118
    u8 pad_0x11c[0x150 - 0x11c];
    UnkActorSlot_l06b490* actors;  // 0x150
    u32 actor_count;               // 0x158
    u8 pad_0x15c[0x4b0 - 0x15c];
    s32 state;  // 0x4b0
    s32 field_0x4b4;
    s32 end_frame;   // 0x4b8
    f32 time;        // 0x4bc
    f32 skip_delay;  // 0x4c0
    f32 fade_time;   // 0x4c4
    f32 start_time;  // 0x4c8
    u8 pad_0x4cc[0x4dc - 0x4cc];
    bool has_listener_ratio;     // 0x4dc
    f32 listener_distance;       // 0x4e0
    f32 min_listener_distance;   // 0x4e4, none when negative
    f32 max_listener_distance;   // 0x4e8, none when negative
    f32 listener_ratio;          // 0x4ec
    WeakHandle* camera;          // 0x4f0
    WeakHandle* controller;      // 0x4f8
    u8 pad_0x500[3];
    bool fades_back;  // 0x503

    f32 EndTime() const { return frame_time * static_cast<f32>(end_frame); }
    bool IsPlaying() const { return static_cast<u32>(state - 1) < 4 || state == 6; }
    UnkCamera_l06b490* Camera() const {
        return reinterpret_cast<UnkCamera_l06b490*>(camera ? camera->target : nullptr);
    }
    UnkCameraController_l06b490* Controller() const {
        return reinterpret_cast<UnkCameraController_l06b490*>(controller->target);
    }
};
static_assert(__builtin_offsetof(UnkCutscene_l06b490, fades_back) == 0x503, "layout");

inline const CCutscene::CTunableCutscene& Tunable_l06b490() {
    return reinterpret_cast<const CCutscene::CTunableCutscene&>(g_tunable_cutscene);
}

inline Vector3 Along_l06b490(const Vector3& from, const Vector3& way, f32 distance) {
    return from + way * distance;
}

inline void Fade_l06b490(void* fx, f32 delay, f32 duration, const CVector3D& color, f32 alpha) {
    fn_7101053c14(fx, delay, duration, &color, alpha);
}

// Ends the cutscene, fading back from black when it asks for that.
inline void End_l06b490(UnkCutscene_l06b490* self) {
    fn_71010694f4(reinterpret_cast<UnkCutscene_l0694f4*>(self));
    if (self->fades_back) {
        Fade_l06b490(g_unk_7101d47310->field_0x1040, 0.0f, self->fade_time - 0.1f, CVector3D{0.0f, 0.0f, 0.0f}, 1.0f);
    }
}

inline const CVector3D& AsCVector3D_l06b490(const Vector3& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

inline void SetListener_l06b490(UnkSoundMgr* sounds, const Vector3& position, const Vector3& ahead, const Vector3& up) {
    fn_710010807c(sounds, &AsCVector3D_l06b490(position), &AsCVector3D_l06b490(ahead), &AsCVector3D_l06b490(up));
}

inline bool IsPositionalSound_l06b490(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), CPositionalSoundComponent::refl_GetClass());
}

static inline void StepSounds_l06b490(f32 dt) {
    const UnkGameManagerIdList* list = reinterpret_cast<const UnkGameManagerIdList*>(fn_710114bbb8());
    for (void **it = list->data, **end = it + list->count; it != end; ++it) {
        const WeakHandle* handle = static_cast<const WeakHandle*>(*it);
        UnkStepped_l06b490* sound = reinterpret_cast<UnkStepped_l06b490*>(handle ? handle->target : nullptr);
        if (sound && !IsPositionalSound_l06b490(reinterpret_cast<ReflectedObject*>(sound)))
            sound = nullptr;
        sound->Update(dt);
        sound->LateUpdate(dt);
    }
}

// Walks the actor slots.
struct UnkActorIter_l06b490 {
    UnkActorSlot_l06b490* p;
    UnkActorSlot_l06b490& operator*() const { return *p; }
    UnkActorSlot_l06b490* operator->() const { return p; }
    UnkActorIter_l06b490& operator++() {
        ++p;
        return *this;
    }
    bool operator!=(const UnkActorIter_l06b490& o) const { return p != o.p; }
};

void fn_710106b490(UnkPlayer_l197e90* player, f32 dt) {
    UnkCutscene_l06b490* self = reinterpret_cast<UnkCutscene_l06b490*>(player);
    if (self->state == 2 || self->state == 6) {
        if (self->field_0x4b4 != 1) {
            f32 now = self->time;
            const f32 end = self->EndTime();
            if (now - 1e-05f <= end && now + 1e-05f >= end)
                now = end;
            if (now >= end) {
                if (self->state == 6) {
                    self->skip_delay -= dt;
                    End_l06b490(self);
                } else {
                    fn_710106a57c(reinterpret_cast<UnkCutscene_l06a57c*>(self));
                }
            }
        }
        if (self->state == 2 && reinterpret_cast<UnkFrameTimer_l06b490*>(g_unk_7101d47328)->time == self->start_time)
            return;
        if (self->state == 6 || self->state == 2) {
            fn_7101069a6c(reinterpret_cast<UnkCutscene_l0694f4*>(self), self->time + dt, false, true);
            const UnkActorIter_l06b490 last{self->actors + self->actor_count};
            for (UnkActorIter_l06b490 slot{self->actors}; slot != last; ++slot) {
                if (dt > 0.0f && slot->game_actor && slot->steps_game_actor) {
                    if (UnkStepped_l06b490* animation = slot->game_actor->animation) {
                        animation->Update(dt);
                        animation->LateUpdate(dt);
                    }
                    if (UnkStepped_l06b490* model = slot->game_actor->model) {
                        model->Update(dt);
                        fn_71011729b4(reinterpret_cast<UnkModelUpdater_l1729b4*>(model), dt, false);
                    }
                }
                fn_7100d7b068(dt, reinterpret_cast<UnkEntityUpd_b0220*>(slot->actor), true);
                if (slot->actor->model)
                    fn_71011729b4(reinterpret_cast<UnkModelUpdater_l1729b4*>(slot->actor->model), dt, false);
                fn_7100d7b1c0(slot->actor, true, dt);
            }
            self->Controller()->time += dt;
            // Put the sound listener on the line from the camera to what it looks at, unless the camera track points
            // at the origin.
            UnkCameraController_l06b490* controller = self->Controller();
            if (controller->track) {
                const Vector3 origin = controller->origin;
                Vector3 position(0.0f, 0.0f, 0.0f);
                Vector3 direction(0.0f, 0.0f, 0.0f);
                f32 a = self->Camera()->field_0xe4;
                f32 b = self->Camera()->field_0xe8;
                fn_71001b46ec(reinterpret_cast<UnkSampler_71001b46ec*>(controller->track->sampler),
                              controller->track_index, &position, &direction, &a, &b, controller->track_time);
                if (!(IsNear(origin.x + position.x, 0.0f) && IsNear(origin.y + position.y, 0.0f) &&
                    IsNear(origin.z + position.z, 0.0f))) {
                    controller = self->Controller();
                    const Vector3 target = controller->target;
                    const Vector3 from = controller->position;
                    const Vector3 way = target - from;
                    const f32 inverse = 1.0f / Length(way);
                    if (!self->has_listener_ratio) {
                        const f32 ratio = 1.0f - inverse * self->listener_distance;
                        self->has_listener_ratio = true;
                        self->listener_ratio = !(ratio >= 1.0f) ? ratio : 1.0f;
                    }
                    const Vector3 forward = way * inverse;
                    Vector3 listener = Along_l06b490(from, way, self->listener_ratio);
                    f32 distance_sq = DistanceSq(target, listener);
                    const f32 min_distance = self->min_listener_distance;
                    if (min_distance >= 0.0f && distance_sq < min_distance * min_distance) {
                        listener = Along_l06b490(from, forward, min_distance);
                        distance_sq = DistanceSq(AsCVector3D_l06b490(target), AsCVector3D_l06b490(listener));
                    }
                    const f32 max_distance = self->max_listener_distance;
                    if (max_distance >= 0.0f && distance_sq > max_distance * max_distance)
                        listener = Along_l06b490(from, forward, max_distance);
                    SetListener_l06b490(g_unk_7101d4d820, listener,
                                        listener + forward * Tunable_l06b490().fDistanceListenerToTarget,
                                        Vector3(0.0f, 1.0f, 0.0f));
                }
            }
            StepSounds_l06b490(dt);
        }
    }
    if (self->IsPlaying()) {
        reinterpret_cast<UnkStepped_l06b490*>(self->Camera())->Update(dt);
        reinterpret_cast<UnkStepped_l06b490*>(self->Camera())->LateUpdate(dt);
    }
    if (self->state == 6) {
        self->skip_delay -= dt;
        if (self->skip_delay < 0.0f || IsNear(self->skip_delay, 0.0f))
            End_l06b490(self);
    }
}

// CAutsniperShootAttack's unit (tools/tu_map.py unit 576): the charge step of the shot. The charge's progress
// (timer over duration) grows one effect part and fades another, sets the charge sound's pitch and volume, fires
// a timeline event past 80% and, once full, enters state 2 and flags the AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CFXComponent.h"
#include "game/UnkTU101.h"
#include "game/UnkTU284.h"
#include "game/UnkTU285.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkEntityWithSound;
base::snd::SoundHandle fn_7100d7c590(UnkEntityWithSound* self, void* a);

// The charge sound's id.
extern u8 g_unk_71726bf830[] __attribute__((visibility("hidden")));
// The timeline event sent past 80% of the charge.
extern const u64 g_unk_71016492a0;

struct UnkSniperPart_l3d6348 {
    u8 pad_0x0[0xb];
    u8 kind;
    u8 pad_0xc[0x1c];
    UnkXformNode node;  // 0x28
};

struct UnkSniperAI_l3d6348 {
    u8 pad_0x0[0x27248];
    bool charged;
};

struct UnkSniperOwner_l3d6348 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240, a CAutsniperAIComponent
    u8 pad_0x248[0x38];
    UnkWorld* fx;  // 0x280
    u8 pad_0x288[0x60];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkSniperOwner_l3d6348, timeline) == 0x2e8, "layout");

struct UnkSniperParams_l3d6348 {
    u8 pad_0x0[0xf0];
    f32 duration;  // 0xf0
    u8 pad_0xf4[0x10];
    f32 pitch_full;    // 0x104
    f32 pitch_start;   // 0x108
    f32 volume_full;   // 0x10c
    f32 volume_start;  // 0x110
};
static_assert(__builtin_offsetof(UnkSniperParams_l3d6348, volume_start) == 0x110, "layout");

struct UnkSniperShootAttack_l3d6348 {
    void** vtable;
    UnkSniperOwner_l3d6348* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkSniperParams_l3d6348* params;  // 0x28
    u8 pad_0x30[0x20];
    u32 state;  // 0x50
    u8 pad_0x54[0x3c];
    f32 timer;  // 0x90
};
static_assert(__builtin_offsetof(UnkSniperShootAttack_l3d6348, timer) == 0x90, "layout");

static inline base::snd::SoundHandle ChargeSound_l3d6348(UnkSniperShootAttack_l3d6348* self) {
    return fn_7100d7c590(reinterpret_cast<UnkEntityWithSound*>(self->owner), g_unk_71726bf830);
}

// The sound a handle is on, null once it is gone.
static inline UnkSound* Resolve_l3d6348(const base::snd::SoundHandle& h) {
    return h.ref && (h.serial != -1) & (h.ref->serial == h.serial) ? h.ref->object : nullptr;
}

// from at t below 0, to at t of 1 or more, in between linearly.
static inline f32 Lerp_l3d6348(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

void fn_71003d6348(UnkSniperShootAttack_l3d6348* self, f32 dt) {
    UnkSniperOwner_l3d6348* owner = self->owner;
    f32 progress = self->timer / self->params->duration;
    f32 scale = Lerp_l3d6348(1.0f, 3.0f, progress * progress);
    UnkTimelineComponent* timeline = owner->timeline;
    UnkWorld* fx = owner->fx;
    if (fx) {
        UnkSniperPart_l3d6348* part = reinterpret_cast<UnkSniperPart_l3d6348*>(fn_7101152b90(fx, 0x8d42b5ae61e25fcaull));
        if (part)
            part = fn_710114e680(reinterpret_cast<UnkObject*>(fx), part->kind) ? part : nullptr;
        base::math::Vector3 v(scale, scale, scale);
        fn_7100207be8(&part->node, &v);
        fx = self->owner->fx;
    }

    f32 fade = (1.0f - progress) * 5.0f;
    f32 alpha = !(fade <= 0.0f) ? (!(fade >= 1.0f) ? fade : 1.0f) : 0.0f;
    if (fx) {
        UnkSniperPart_l3d6348* part = reinterpret_cast<UnkSniperPart_l3d6348*>(fn_7101152b90(fx, 0xb79a735ccb508b0eull));
        if (part && fn_710114e668(reinterpret_cast<UnkObject*>(fx), part->kind)) {
            base::math::Vector3 v(alpha, alpha, alpha);
            fn_7100208fa4(&part->node, &v);
        }
    }

    UnkSniperParams_l3d6348* params = self->params;
    f32 pitch = Lerp_l3d6348(params->pitch_start, params->pitch_full, progress);
    f32 volume = Lerp_l3d6348(params->volume_start, params->volume_full, progress);
    if (Resolve_l3d6348(ChargeSound_l3d6348(self))) {
        fn_7100105da8(reinterpret_cast<UnkInterp_7100105d34*>(Resolve_l3d6348(ChargeSound_l3d6348(self))), pitch, 0.2f);
        fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(Resolve_l3d6348(ChargeSound_l3d6348(self))), volume,
                      false, 0.2f);
    }

    self->timer += dt;
    f32 now = self->timer / self->params->duration;
    if (progress < 0.8f && now > 0.8f) {
        u32 mask = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_71016492a0, &mask, false, -1.0f);
    }
    if (self->timer >= self->params->duration) {
        self->timer = 0.0f;
        if (self->state != 2) {
            self->state = 2;
            ReflectedObject* ai = self->owner->ai;
            UnkSniperAI_l3d6348* found = fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003da2e0())
                                             ? reinterpret_cast<UnkSniperAI_l3d6348*>(ai)
                                             : nullptr;
            found->charged = true;
        }
    }
}

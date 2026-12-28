// UnkTU437 (the CAimComponent unit): lets go of the aim after `gun` has fired. Per the aim state's kind it
// steers the angle, sends the animation the current action again from the player's position when the gun asks
// for it, and in state 3 points the camera effect from the owner to the aimed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkVec.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkAimUpdate_b49;
struct UnkAimUpdate_l351830;

void TurnAimAngleTowardTargetWithBandSpeed(UnkAimUpdate_b49* self, f32 dt, f32 value);
char* fn_7100927a1c(char* p0);

extern __attribute__((visibility("hidden"))) CStrId g_unk_71726b16b8;  // the camera effect's preset

// An angle in radians.
struct UnkAngle_l349b30 {
    f32 radians;
};

struct UnkMelee_l349b30 {
    using StateFn = s32 (*)(UnkMelee_l349b30*);
    StateFn* vtable;
    s32 State() { return vtable[0x520 / 8](this); }
};

struct UnkAimedEntity_l349b30 {
    u8 pad_0x0[0x240];
    UnkMelee_l349b30* melee;  // 0x240
};

struct UnkAimGuns_l349b30 {
    u8 pad_0x0[0x12c];
    u32 field_0x12c;
};

struct UnkAimOwner_l349b30 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkAimGuns_l349b30* guns;  // 0x2a8
};

struct UnkAimState_l349b30 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkAimComponent_l349b30 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l349b30* owner;  // 0x30
    u8 pad_0x38[0x50 - 0x38];
    UnkAimState_l349b30* state;  // 0x50
    u8 pad_0x58[0x2c0 - 0x58];
    f32 band_lo;  // 0x2c0
    f32 band_hi;  // 0x2c4
    u8 pad_0x2c8[0x4cc - 0x2c8];
    u32 field_0x4cc;
    u8 pad_0x4d0[0x570 - 0x4d0];
    bool active;  // 0x570
    u8 pad_0x571[0x580 - 0x571];
    u8 aim[8];                      // 0x580
    UnkAngle_l349b30 target_angle;  // 0x588
    u8 pad_0x58c[0x680 - 0x58c];
    WeakHandle* target;  // 0x680
    u8 pad_0x688[0x968 - 0x688];
    bool releasing;  // 0x968
};
static_assert(__builtin_offsetof(UnkAimComponent_l349b30, target_angle) == 0x588, "layout");
static_assert(__builtin_offsetof(UnkAimComponent_l349b30, releasing) == 0x968, "layout");

struct UnkAimWeapon_l349b30 {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkAimWeapon_l349b30*)>(vtable[0])(this);
    }
    bool vf_0x1c0() { return reinterpret_cast<bool (*)(UnkAimWeapon_l349b30*)>(vtable[0x1c0 / 8])(this); }
};

struct UnkVec_l349b30 {
    f32 x, y, z;
};

static inline UnkVec_l349b30 operator-(const UnkVec_l349b30& a, const UnkVec_l349b30& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

// Scales the vector to unit length in place.
static inline void Normalize(UnkVec_l349b30& v) {
    f32 inv = 1.0f / (__builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

static inline UnkVec_l349b30 Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Moves an angle inside the component's band of invalid angles to the band's nearer end.
static inline void LeaveBand(const UnkAimComponent_l349b30* self, UnkAngle_l349b30& angle) {
    if (self->band_lo >= 0.0f && self->band_hi >= 0.0f) {
        f32 radians = angle.radians;
        f32 middle = self->band_lo + (self->band_hi - self->band_lo) * 0.5f;
        if (radians > self->band_lo && radians < middle)
            angle.radians = self->band_lo;
        else if (radians >= middle && radians < self->band_hi)
            angle.radians = self->band_hi;
    }
}

static inline bool CanTurnCamera(UnkCameraCtrl* camera) {
    return reinterpret_cast<bool (*)(UnkCameraCtrl*)>(camera->vtable[0x108 / 8])(camera);
}

static const u64 kActionTrack = 0xf4061ff25a2163d6;

void fn_7100349b30(UnkAimComponent_l349b30* self, UnkAimWeapon_l349b30* gun) {
    self->releasing = true;
    self->field_0x4cc = 0;
    if (self->active) {
        UnkAnimationComponent* animation = self->owner->animation;
        if (self->state) {
            switch (self->state->kind) {
            case 2: {
                f32 radians = fn_71003460ec(reinterpret_cast<UnkAimUpdate_b49*>(self), self->aim, 0x17, -1.0f);
                UnkAngle_l349b30 angle = {radians < 0.0f ? radians + 6.2831855f : radians};
                LeaveBand(self, angle);
                self->target_angle = angle;
                TurnAimAngleTowardTargetWithBandSpeed(reinterpret_cast<UnkAimUpdate_b49*>(self), -1.0f,
                                                      self->target_angle.radians);
                break;
            }
            case 3:
                fn_710034a170(reinterpret_cast<UnkAimUpdate_l351830*>(self), -1.0f, 1);
                break;
            case 1:
                fn_710034a7b4(reinterpret_cast<UnkAimUpdate_b49*>(self), -1.0f);
                break;
            }
        }
        if (UnkAimGuns_l349b30* guns = self->owner->guns)
            guns->field_0x12c = 0;

        if (animation && gun->vf_0x1c0()) {
            u64 action = fn_7101177ae8(animation, kActionTrack)->data->Key();
            UnkSendAction(animation, action, kActionTrack, 2, g_action_blend_time_zero,
                          g_anim_time_ref_from_playing_fraction, base::global::timeline::AllLayers().bits);
            fn_7101176a88(reinterpret_cast<UnkActorTarget*>(animation), true);
        }

        if (self->state && self->state->kind == 3 && self->target && self->target->target) {
            UnkMelee_l349b30* melee = reinterpret_cast<UnkAimedEntity_l349b30*>(self->target->target)->melee;
            if (melee && melee->State() == 0) {
                CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
                if (holder) {
                    UnkCameraCtrl* current = fn_71010e2080(holder);
                    if (current && fn_710009d50c(current->vf_0x0(), fn_7100927674()))
                        fn_7100927a1c(reinterpret_cast<char*>(current));
                }
                if (!gun || !fn_710009d50c(gun->vf_0x0(), fn_7100832034())) {
                    UnkCameraCtrl* camera = holder ? fn_71010e2080(holder) : nullptr;
                    if (camera && CanTurnCamera(camera)) {
                        UnkVec_l349b30 dir = Pos(reinterpret_cast<UnkActor*>(self->target->target)) -
                                             Pos(reinterpret_cast<UnkActor*>(self->owner));
                        Normalize(dir);
                        fn_7100e038b0(g_unk_7101d47310, &g_unk_71726b16b8, reinterpret_cast<UnkVec*>(&dir), 0);
                    }
                }
            }
        }
    }
    self->releasing = false;
}

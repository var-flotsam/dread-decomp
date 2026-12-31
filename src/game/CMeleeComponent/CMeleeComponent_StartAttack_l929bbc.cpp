// CMeleeComponent's unit (tools/tu_map.py unit 1421): starts a melee attack. A player without a movement first asks
// the game manager for one. A held grab throws instead; otherwise the melee action starts (fn_710092ab38), the
// attack listens to the owner's animation, the gun stops, and the owner turns by a quarter turn towards its
// movement's side or towards the stick. The attack's side, its time and the running lists are then recorded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CGrabComponent.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassDashMeleeTrack.h"
#include "reflected/CCharClassTurnTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkMelee3_ovb0041;
struct UnkMeleeComponent_l92ab38;
bool fn_710092ab38(UnkMeleeComponent_l92ab38* self);
u32 fn_7100931fe4();
char* fn_710113f200(char* p0);
char* fn_71003529e4(char* p0);
char* fn_71009ed4ec(char* p0);

constexpr f32 kHalfPi_l929bbc = 1.57079637f;

// The game manager's state flags as read here.
struct UnkMeleeGameState_l929bbc {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
};

struct UnkMeleeInput_l929bbc {
    u8 pad_0x0[0x9ec];
    Vector3 stick;  // 0x9ec
};

struct UnkMeleeAimState_l929bbc {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkMeleeAim_l929bbc {
    u8 pad_0x0[0x50];
    UnkMeleeAimState_l929bbc* state;  // 0x50
    u8 pad_0x58[0x969 - 0x58];
    bool field_0x969;
};

// A state of the movement's state machine.
struct UnkMeleeState_l929bbc {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkMeleeMovement_l929bbc {
    void** vtable;
    u8 pad_0x8[0x50];
    f32 side;  // 0x58: the side it faces, by its sign
    u8 pad_0x5c[0x2d08 - 0x5c];
    UnkMeleeState_l929bbc* state;  // 0x2d08: the current state
    u8 pad_0x2d10[0x8];
    base::UnkCountedArray<UnkMeleeState_l929bbc*, 15> states;  // 0x2d18

    bool vf_0x170() { return reinterpret_cast<bool (*)(UnkMeleeMovement_l929bbc*)>(vtable[0x170 / 8])(this); }
    void vf_0x208(const Vector3* dir) {
        reinterpret_cast<void (*)(UnkMeleeMovement_l929bbc*, const Vector3*)>(vtable[0x208 / 8])(this, dir);
    }
};

struct UnkMeleeOwner_l929bbc {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1d8 - 0x94];
    UnkMeleeInput_l929bbc* input;  // 0x1d8
    u8 pad_0x1e0[0x208 - 0x1e0];
    UnkMeleeMovement_l929bbc* movement;  // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x260 - 0x228];
    char* grab;  // 0x260
    u8 pad_0x268[0x2a8 - 0x268];
    char* gun;                 // 0x2a8
    UnkMeleeAim_l929bbc* aim;  // 0x2b0
    u8 pad_0x2b8[0x3c0 - 0x2b8];
    bool turned;  // 0x3c0

    void SetAngle(const Vector3& angle) {
        transform.SetAngle(angle);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkMeleeOwner_l929bbc, turned) == 0x3c0, "layout");

// The callback the component hooks up to the owner's animation.
struct UnkMeleeTrackLink_l929bbc {
    u8 pad_0x0[0x8];
    void* context;
    u32 (*callback)();
};

struct UnkMeleeStart_l929bbc {
    u8 pad_0x0[0x30];
    UnkMeleeOwner_l929bbc* owner;  // 0x30
    u8 pad_0x38[0x90 - 0x38];
    u8 active;  // 0x90
    u8 pad_0x91[3];
    f32 time;      // 0x94
    bool dashing;  // 0x98
    u8 pad_0x99[3];
    f32 start_time;  // 0x9c: the game time
    f32 facing;      // 0xa0: the owner's yaw
    bool pending;    // 0xa4
    u8 pad_0xa5[3];
    UnkMeleeTrackLink_l929bbc link;  // 0xa8
    UnkWeakRef handle;               // 0xc0
    u8 pad_0xc8[0xe0 - 0xc8];
    u32 field_0xe0;
    u8 pad_0xe4[0x164 - 0xe4];
    u32 field_0x164;
    u8 pad_0x168[0x1f8 - 0x168];
    u8 field_0x1f8[0x88];
    f32 field_0x280;
};
static_assert(__builtin_offsetof(UnkMeleeStart_l929bbc, field_0x280) == 0x280, "layout");

static inline bool NearZero_l929bbc(f32 v, f32 eps) {
    return v - eps <= 0.0f && v + eps >= 0.0f;
}

static inline bool Near_l929bbc(f32 a, f32 b, f32 eps) {
    return a - eps <= b && a + eps >= b;
}

static inline f32 Sign_l929bbc(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// The angle the stick is held at, above or below the horizontal; -pi when it is not held.
static inline f32 StickAngle_l929bbc(const Vector3& stick) {
    if (NearZero_l929bbc(stick.z, 0.001f))
        return -3.14159274f;
    return atan2f(stick.y, fabsf(stick.x));
}

static inline bool IsBusy_l929bbc(const UnkMeleeGameState_l929bbc* state) {
    return (state->field_0xc8 != 0 || state->field_0x10c) && state->field_0xc4 && !state->field_0xc6;
}

// The kind of movement to ask for: 3 when the owner can run into the attack.
static inline bool CanRun_l929bbc(UnkMeleeOwner_l929bbc* owner) {
    UnkMeleeInput_l929bbc* input = owner->input;
    if (!input)
        return false;
    const f32 angle = StickAngle_l929bbc(input->stick);
    const bool below = angle <= g_tunable_aim.fFrontUpUp;
    const auto* state = reinterpret_cast<const UnkMeleeGameState_l929bbc*>(g_unk_7101d47310);
    return below && angle >= g_tunable_aim.fFrontDownDown && !IsBusy_l929bbc(state);
}

static inline u32 MovementKind_l929bbc(UnkMeleeOwner_l929bbc* owner) {
    return CanRun_l929bbc(owner) ? 3 : 2;
}

// The movement's current state when it is the one a step belongs to.
static inline UnkFootstepMode* StepState_l929bbc(UnkMeleeMovement_l929bbc* movement) {
    const u32 id = fn_71009a60fc();
    UnkMeleeState_l929bbc** slot;
    UnkFootstepMode* state = nullptr;
    if (id < 15 && base::FindStateSlot(movement->states.storage, movement->states.count, static_cast<s32>(id), slot))
        state = reinterpret_cast<UnkFootstepMode*>(*slot);
    return state == reinterpret_cast<UnkFootstepMode*>(movement->state) ? state : nullptr;
}

// Whether the movement lets the owner turn.
static inline bool CanTurn_l929bbc(UnkMeleeMovement_l929bbc* movement) {
    if (!fn_71009e12d0(movement))
        return true;
    if (!fn_71009e6434(reinterpret_cast<UnkHelper*>(movement)))
        return false;
    return fn_71009ae798(StepState_l929bbc(movement));
}

// Takes the link off the object the handle refers to, if any, and drops the handle.
static inline void Unhook_l929bbc(UnkMeleeStart_l929bbc* self, UnkMeleeTrackLink_l929bbc* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
}

static inline UnkMeleeOwner_l929bbc* Player_l929bbc() {
    return reinterpret_cast<UnkMeleeOwner_l929bbc*>(fn_7100dec788(g_unk_7101d47310));
}

void fn_7100929bbc(UnkMelee3_ovb0041* self_) {
    auto* self = reinterpret_cast<UnkMeleeStart_l929bbc*>(self_);
    UnkMeleeOwner_l929bbc* player = Player_l929bbc();
    if (!Player_l929bbc()->movement) {
        u32 kind = MovementKind_l929bbc(self->owner);
        fn_7100df31b8(g_unk_7101d47310, true, false, kind, CStrId::Empty(), true);
        self->pending = true;
    }
    if (!Player_l929bbc()->movement)
        return;

    self->pending = false;
    if (player->aim)
        player->aim->field_0x969 = false;
    char* grab = player->grab;
    if (grab && fn_710113d83c(grab)) {
        fn_710113f200(grab);
    } else if (!fn_710092ab38(reinterpret_cast<UnkMeleeComponent_l92ab38*>(self))) {
        self->dashing = false;
    } else {
        UnkAnimationComponent* animation = self->owner->animation;
        self->dashing = fn_710117b348(animation, CCharClassDashMeleeTrack::refl_GetClass());
        UnkMeleeTrackLink_l929bbc* link = &self->link;
        link->context = self;
        link->callback = fn_7100931fe4;
        UnkWeakTarget* track = reinterpret_cast<UnkWeakTarget*>(animation);
        Unhook_l929bbc(self, link);
        if (track) {
            fn_7100316018(track, &self->handle);
            fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
        }
        if (self->active != 1) {
            self->active = 1;
            self->time = 0.0f;
        }

        if (self->owner->gun)
            fn_7100839b00(self->owner->gun, false);
        UnkMeleeMovement_l929bbc* movement = self->owner->movement;
        UnkMeleeAim_l929bbc* aim = self->owner->aim;
        if (movement) {
            fn_71009e85f4(movement, true);
            if (!movement->vf_0x170() || (aim && aim->state && aim->state->kind == 2)) {
                f32 side = movement->side;
                const bool can_turn = CanTurn_l929bbc(movement);
                f32 yaw = self->owner->transform.GetAngle().y;
                if (can_turn && side * yaw < 0.0f)
                    self->owner->SetAngle(Vector3(0.0f, Sign_l929bbc(side) * kHalfPi_l929bbc, 0.0f));
            } else if (UnkMeleeInput_l929bbc* input = self->owner->input) {
                if (!fn_710117b348(animation, CCharClassTurnTrack::refl_GetClass()) &&
                    !(movement->state && movement->state->id == 3) && CanTurn_l929bbc(movement)) {
                    const Vector3 stick = input->stick;
                    const f32 angle = StickAngle_l929bbc(stick);
                    if (angle <= g_tunable_aim.fFrontUpUp && angle >= g_tunable_aim.fFrontDownDown) {
                        f32 side = Sign_l929bbc(stick.x);
                        f32 yaw = self->owner->transform.GetAngle().y;
                        if (Near_l929bbc(fabsf(yaw), kHalfPi_l929bbc, 1e-5f) && side * yaw < 0.0f) {
                            self->owner->SetAngle(Vector3(0.0f, side * kHalfPi_l929bbc, 0.0f));
                            f32 turned = Sign_l929bbc(self->owner->transform.GetAngle().y);
                            const Vector3 dir(turned, turned * 0.0f, turned * 0.0f);
                            movement->vf_0x208(&dir);
                        }
                    }
                }
            }
        }
        if (aim) {
            fn_71003529e4(reinterpret_cast<char*>(aim));
            fn_710034f8d8(aim);
        }
        self->facing = self->owner->transform.GetAngle().y;
        self->start_time = g_unk_7101d47310->field_0x2444;
        if (self->owner->movement)
            fn_71009ed4ec(reinterpret_cast<char*>(self->owner->movement));
        fn_7100874460(self->field_0x1f8, reinterpret_cast<UnkWeakTarget**>(&self->owner));
    }
    self->field_0xe0 = 0;
    self->field_0x164 = 0;
    self->field_0x280 = 1.0f;
}

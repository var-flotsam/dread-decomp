// UnkTU1501 (CSamusMovement's unit): reads the player's input for this frame: the stick (or the forced direction) and
// the button events since the last one, then sets where the body wants to go, how fast it runs there and whether a
// jump starts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CActorComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU437.h"
#include "game/UnkVec3fOps.h"
#include "reflected/CCharClassIgnoreJumpTrack.h"
#include "types.h"

using base::math::Vector3;

struct UnkMovement_l9eae2c;
struct UnkAirState_l989278;
struct UnkAbility;
struct UnkPlayer;

// A direction in the plane, copied word by word like base::math::Vector3.
struct UnkStickDir_l9e1714 {
    f32 x, y;

    UnkStickDir_l9e1714(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkStickDir_l9e1714(const UnkStickDir_l9e1714& o) { *this = o; }
    UnkStickDir_l9e1714& operator=(const UnkStickDir_l9e1714& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        return *this;
    }

    f32 Length() const { return sqrtf(x * x + y * y); }
};

// The stick: its direction and how far it is pushed.
struct UnkStick_l9e1714 {
    UnkStickDir_l9e1714 dir;
    f32 length;
};

bool fn_71010dae64(void* movement);                                 // Whether a direction is forced on it.
u64 fn_710006c578(char* p0);
bool fn_71008723fc(void* input, u32 button);                        // Whether the track or block list blocks this action.
bool fn_7100345180(void* gun, f32* high, f32* low);                 // The aim's own limits, when it has any.
u32 fn_71009e0db0(char* p0);
void fn_71009eae2c(UnkMovement_l9eae2c* self);
void fn_7100989ef0(UnkAirState_l989278* self, bool flag);
UnkAbility* fn_7100df56c0(UnkPlayer* self);

struct UnkInput_l9e1714 {
    u8 pad_0x0[0x9ec];
    UnkStick_l9e1714 stick;  // 0x9ec
};

struct UnkGun_l9e1714 {
    u8 pad_0x0[0x35c];
    f32 last_shot;  // 0x35c
};

struct UnkMelee_l9e1714 {
    u8 pad_0x0[0x174];
    f32 field_0x174;
    bool field_0x178;
    f32 field_0x17c;
};

struct UnkOwner_l9e1714 {
    u8 pad_0x0[0x1d8];
    UnkInput_l9e1714* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkMelee_l9e1714* melee;  // 0x2a8
    UnkGun_l9e1714* gun;      // 0x2b0
};

// A button event (0x1c bytes).
struct UnkButtonEvent_l9e1714 {
    enum Type : u32 { kPressed = 1, kReleased = 2, kChanged = 3 };
    enum Button : u32 { kAxisY = 0x2, kMelee = 0x4, kFire = 0x10, kJump = 0x20, kSlide = 0x8000, kMagnet = 0x40000 };

    Button button;  // 0x0
    Type type;      // 0x4
    u8 pad_0x8[0x10];
    f32 value;  // 0x18
};
static_assert(sizeof(UnkButtonEvent_l9e1714) == 0x1c, "");

// The movement's state machine's current state.
struct UnkState_l9e1714 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void Jump();  // vf_0x98

    u8 pad_0x8[8];
    s32 mode;  // 0x10
    u8 pad_0x14[0x194 - 0x14];
    f32 field_0x194;
    u8 pad_0x198[4];
    s32 field_0x19c;
};
static_assert(__builtin_offsetof(UnkState_l9e1714, field_0x19c) == 0x19c, "");

// What the movement keeps of the input (+0x22f8).
struct UnkInputState_l9e1714 {
    bool ignore;  // 0x0
    u8 pad_0x1;
    bool jump_released;  // 0x2
    u8 pad_0x3;
    f32 hold;            // 0x4
    bool buffer_jump;    // 0x8
    u8 pad_0x9[3];
    f32 buffered_jump;  // 0xc
    u8 pad_0x10[8];
    bool down;  // 0x18
};

// The slide's request (+0x51a4).
struct UnkSlideInput_l9e1714 {
    bool field_0x0;
    bool field_0x1;
    u8 pad_0x2[0x29 - 0x2];
    bool in_air;  // 0x29
    u8 pad_0x2a[2];
    f32 time_left;  // 0x2c
    u8 pad_0x30[0x7c - 0x30];
    bool field_0x7c;
};

struct UnkMovement_l9e1714 {
    u8 pad_0x0[0x30];
    UnkOwner_l9e1714* owner;  // 0x30
    u8 pad_0x38[8];
    Vector3 wanted;  // 0x40
    u8 pad_0x4c[0x58 - 0x4c];
    Vector3 facing;  // 0x58
    u8 pad_0x64[0x7c - 0x64];
    f32 speed;  // 0x7c
    u8 pad_0x80[0xf9 - 0x80];
    bool on_ground;  // 0xf9
    u8 pad_0xfa[0x3a8 - 0xfa];
    bool field_0x3a8;
    u8 pad_0x3a9[0x6e8 - 0x3a9];
    UnkStick_l9e1714 stick;  // 0x6e8
    u8 pad_0x6f4[0x708 - 0x6f4];
    u8 forced[0x7e4 - 0x708];  // 0x708
    bool field_0x7e4;
    u8 pad_0x7e5[0x22e4 - 0x7e5];
    u32 event_count;                 // 0x22e4
    UnkButtonEvent_l9e1714* events;  // 0x22e8
    u8 pad_0x22f0[0x22f8 - 0x22f0];
    UnkInputState_l9e1714 input;  // 0x22f8
    u8 pad_0x2314[0x233c - 0x2314];
    f32 push;  // 0x233c
    u8 pad_0x2340[0x2d08 - 0x2340];
    UnkState_l9e1714* state;  // 0x2d08
    u8 pad_0x2d10[0x2da8 - 0x2d10];
    u8 air_state[0x148];  // 0x2da8
    f32 air_limit;        // 0x2ef0
    u8 pad_0x2ef4[0x2f48 - 0x2ef4];
    bool air_jump;  // 0x2f48
    u8 pad_0x2f49[0x51a4 - 0x2f49];
    UnkSlideInput_l9e1714 slide;  // 0x51a4

    // Its state, when it is the air one.
    UnkState_l9e1714* AirState() const { return state && state->mode == 1 ? state : nullptr; }

    bool HasTrack(const base::reflection::CClass* (*cls)()) const {
        return owner->animation && fn_710117b348(owner->animation, cls());
    }
};
static_assert(__builtin_offsetof(UnkMovement_l9e1714, input) == 0x22f8, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9e1714, push) == 0x233c, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9e1714, state) == 0x2d08, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9e1714, slide) == 0x51a4, "layout");

struct UnkAimLimits_l9e1714 {
    u8 pad_0x0[0xa8];
    f32 high;  // 0xa8
    u8 pad_0xac[4];
    f32 crouch;  // 0xb0
    u8 pad_0xb4[4];
    f32 low;  // 0xb8
};
struct UnkOpticTunable_l9e1714 {
    u8 pad_0x0[0x38];
    s32 mode;  // 0x38
};
struct UnkMoveTunable_l9e1714 {
    u8 pad_0x0[0x3d];
    bool field_0x3d;
    u8 pad_0x3e[0x58 - 0x3e];
    f32 longest_hold;  // 0x58
};
struct UnkSlideTunable_l9e1714 {
    u8 pad_0x0[0x3c];
    f32 air_time;  // 0x3c
};

static inline const UnkAimLimits_l9e1714& AimLimits() {
    return reinterpret_cast<const UnkAimLimits_l9e1714&>(g_tunable_aim);
}

static inline const UnkMoveTunable_l9e1714& MoveTunable() {
    return reinterpret_cast<const UnkMoveTunable_l9e1714&>(g_tunable_player_movement);
}

static inline bool IsNear(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

inline bool IsBetween_l9e1714(const f32& value, const f32& low, const f32& high) {
    return value <= high && value >= low;
}

// Whether a button event starts a move that turns the body round.
static inline bool StartsMove(const UnkMovement_l9e1714* self, const UnkButtonEvent_l9e1714& event) {
    switch (event.type) {
    case UnkButtonEvent_l9e1714::kPressed:
        switch (event.button) {
        case UnkButtonEvent_l9e1714::kMelee:
        case UnkButtonEvent_l9e1714::kFire:
        case UnkButtonEvent_l9e1714::kJump:
        case UnkButtonEvent_l9e1714::kSlide:
        case UnkButtonEvent_l9e1714::kMagnet:
            return true;
        default:
            return false;
        }
    case UnkButtonEvent_l9e1714::kChanged:
        if (event.button == UnkButtonEvent_l9e1714::kMelee) {
            const UnkMelee_l9e1714* melee = self->owner->melee;
            if (melee && melee->field_0x178 && melee->field_0x17c >= melee->field_0x174)
                return true;
        }
        return false;
    default:
        return false;
    }
}

// Whether the camouflage keeps the player from running and jumping.
static inline bool IsHeldBack(const UnkMovement_l9e1714* self) {
    return !MoveTunable().field_0x3d && self->field_0x7e4 && !fn_7100df5740(g_unk_7101d47310);
}

static inline void SetMove(UnkMovement_l9e1714* self, const Vector3& wanted, const Vector3& facing, f32 speed) {
    if (fn_710024fbc8(self)) {
        self->wanted = wanted;
        if (!(fn_71009e0db0(reinterpret_cast<char*>(self)) & 1))
            self->facing = facing;
        self->speed = speed;
    }
}

// Jumps, unless a track says to ignore it, and maybe to keep it for later.
static inline void StartJump(UnkMovement_l9e1714* self) {
    UnkTrackQuery found = {fn_7100d0dbe8(), nullptr, -1.0f};
    if (self->owner && self->owner->animation)
        fn_710117b08c(self->owner->animation, &found);
    if (found.result) {
        self->input.buffer_jump = static_cast<const CCharClassIgnoreJumpTrack*>(found.result)->bBufferInput;
        return;
    }
    bool can_jump = fn_71009e9bb8(reinterpret_cast<UnkSamusMovement_l9e13b4*>(self));
    self->input.buffer_jump = false;
    if (can_jump && self->state)
        self->state->Jump();
}

// CLEANUP(steering): __builtin_expect: +0x3a8 in the buffered jump's test: the reload of the input state's address
// and the second copy of the block that clears `hold`
// CLEANUP(steering): __builtin_expect: `longest > hold`: the direction of the branch to the air jump's test
// CLEANUP(steering): __builtin_expect: the first test of `air_jump`: with the first one, the same reload
void fn_71009e1714(UnkMovement_l9e1714* self, f32 dt) {
    UnkInputState_l9e1714& input = self->input;

    const UnkInput_l9e1714* pad = self->owner->input;
    UnkStickDir_l9e1714 stick(0.0f, 0.0f);
    f32 push_x = 0.0f;
    f32 stick_length = 0.0f;
    if (pad) {
        stick = pad->stick.dir;
        push_x = stick.x;
        stick_length = pad->stick.length;
    }

    if (self->push > 0.0f) {
        const bool centred = IsNear(push_x, 0.0f);
        if (push_x < 0.0f || centred)
            self->push = 0.0f;
    } else if (self->push < 0.0f) {
        const bool centred = IsNear(push_x, 0.0f);
        if (push_x > 0.0f || centred)
            self->push = 0.0f;
    }

    Vector3 wanted(0.0f, 0.0f, 0.0f);
    if (input.ignore || (self->owner->input && fn_710087238c(reinterpret_cast<UnkInputComponent*>(self->owner->input)))) {
        stick = UnkStickDir_l9e1714(0.0f, 0.0f);
        stick_length = 0.0f;
        self->event_count = 0;
    }

    UnkSlideInput_l9e1714& slide = self->slide;
    if (fn_71010dae64(self)) {
        stick = *reinterpret_cast<const UnkStickDir_l9e1714*>(fn_710006c578(reinterpret_cast<char*>(self->forced)));
        stick_length = stick.Length();
    }

    bool released = false;
    bool down = false;
    bool jump = false;
    bool turn = false;
    for (u32 i = 0; i < self->event_count; ++i) {
        const UnkButtonEvent_l9e1714& event = self->events[i];
        turn = turn || StartsMove(self, event);
        switch (event.type) {
        case UnkButtonEvent_l9e1714::kPressed:
            switch (event.button) {
            case UnkButtonEvent_l9e1714::kAxisY:
                down |= event.value < 0.0f;
                break;
            case UnkButtonEvent_l9e1714::kSlide:
                if (!fn_71009e1fd4(reinterpret_cast<UnkGroundPlayer_b52*>(self))) {
                    if (!self->on_ground) {
                        slide.in_air = true;
                        slide.time_left = reinterpret_cast<const UnkSlideTunable_l9e1714&>(g_tunable_samus_movement).air_time;
                    }
                    slide.field_0x0 = true;
                    slide.field_0x1 = true;
                }
                break;
            case UnkButtonEvent_l9e1714::kJump:
                jump = true;
                break;
            default:
                break;
            }
            break;
        case UnkButtonEvent_l9e1714::kReleased:
            released |= event.button == UnkButtonEvent_l9e1714::kJump;
            break;
        default:
            break;
        }
    }
    self->event_count = 0;

    input.jump_released = released;
    f32& hold = input.hold;
    if (released)
        hold += dt;
    else
        hold = 0.0f;
    if (input.buffered_jump > 0.0f && __builtin_expect(self->field_0x3a8, 0) && !input.buffer_jump &&
        (!self->owner->input || !fn_71008723fc(self->owner->input, UnkButtonEvent_l9e1714::kJump))) {
        jump = true;
        input.buffered_jump = 0.0f;
    }

    f32 angle = -3.1415927f;
    if (!IsNear(stick_length, 0.0f))
        angle = atan2f(stick.y, fabsf(stick.x));

    // The body moves when the angle is within the aim's own limits, or the tunable's when it has none.
    f32 speed = 0.0f;
    f32 high = 0.0f;
    f32 low = 0.0f;
    bool moves = false;
    if (self->owner->gun && fn_7100345180(self->owner->gun, &high, &low))
        moves = IsBetween_l9e1714(angle, low, high);
    else
        moves = IsBetween_l9e1714(angle, AimLimits().low, AimLimits().high);
    if (moves) {
        wanted = stick.x > 0.0f ? Vector3(1.0f, 0.0f, 0.0f) : Vector3(-1.0f, 0.0f, 0.0f);
        speed = 1.0f;
        if ((self->HasTrack(fn_7100cf3a18) && angle < AimLimits().crouch) ||
            (!self->on_ground && self->owner->gun &&
             self->owner->gun->last_shot + 0.04f > g_unk_7101d47310->field_0x2444))
            speed = 0.0f;
        turn = true;
    }

    if ((stick.x < 0.0f || stick.x > 0.0f) && slide.in_air && slide.time_left > 0.0f &&
        fn_71009e1fd4(reinterpret_cast<UnkGroundPlayer_b52*>(self)))
        slide.in_air = false;

    if (reinterpret_cast<const UnkOpticTunable_l9e1714&>(g_tunable_ability_optic_camouflage).mode == 1) {
        if (fn_7100df5740(g_unk_7101d47310)) {
            speed = 0.0f;
            jump = false;
        }
    }
    if (IsHeldBack(self))
        speed = 0.0f;
    input.down = down && moves;

    UnkAbility* ability = fn_7100df56c0(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    if (ability && fn_710030a7b8(ability))
        moves = false;

    self->stick.dir = stick;
    self->stick.length = stick_length;
    const Vector3& facing = moves ? wanted : self->facing;
    SetMove(self, wanted, facing, speed);
    if (turn)
        fn_71009eaa88(self);

    if (hold > 0.0f && hold <= MoveTunable().longest_hold && self->AirState() && self->air_limit > hold) {
        if (!(self->HasTrack(fn_7100d272e8) && self->AirState() && self->AirState()->field_0x19c > 0)) {
            f32 longest = self->AirState() ? self->AirState()->field_0x194 : 0.0f;
            if (__builtin_expect(longest > hold, 1)) {
                if (!__builtin_expect(self->air_jump, 1))
                    fn_7100989ef0(reinterpret_cast<UnkAirState_l989278*>(self->air_state), false);
                if (self->air_jump)
                    jump = true;
            }
        }
    }

    if (jump && !IsHeldBack(self))
        StartJump(self);

    if (!IsNear(self->push, 0.0f))
        SetMove(self, wanted, facing, 0.0f);
    fn_71009eae2c(reinterpret_cast<UnkMovement_l9eae2c*>(self));
    slide.field_0x7c = false;
}

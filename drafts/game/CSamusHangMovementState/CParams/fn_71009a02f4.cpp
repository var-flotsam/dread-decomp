// CSamusHangMovementState::CParams unit: the hang state's update. It runs the movement state's update, counts the
// time and, while hanging on a ledge, checks the stick for a jump off (fn_71009a0f30) or a climb (vf_0x98); off a
// ledge it stops the movement or reports a transition to its target. Names and layouts are placeholders.
#include <math.h>

#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CMovementComponent.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkDesc16_l9b0d24.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "reflected/CCharClassAllowEarlyJumpOverHangTrack.h"
#include "reflected/CCharClassIgnoreClimbTrack.h"
#include "types.h"

void fn_71009b0d24(void* object, void* arg);
struct UnkSamusHangState3_ovb0041;
void fn_71009a0104(UnkSamusHangState3_ovb0041* self);
struct UnkHangParams_l9a0c80;
void fn_71009a0c80(UnkHangParams_l9a0c80* self);
bool fn_7100342ee4(u32 region, f32 x, f32 y);
char* fn_710034eaa8(char* p0, u32 p1);

struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;

struct __attribute__((packed, aligned(4))) UnkTrackBlend {
    u64 kind;
    f32 value;
};
static_assert(sizeof(UnkTrackBlend) == 0xc, "UnkTrackBlend layout");

// A movement transition: an id (-1 for none), the two descriptors of UnkSpitSend.h and a mask.
struct UnkMoveTransition_l9b0d24 {
    s64 id;
    UnkDesc16_l9b0d24 desc;
    UnkTrackBlend blend;
    u32 field_0x24;
    u32 mask;

    UnkMoveTransition_l9b0d24(UnkDesc16_l9b0d24 d, UnkTrackBlend b, u32 m)
        : id(-1), desc(d), blend(b), field_0x24(0), mask(m) {}
    UnkMoveTransition_l9b0d24()
        : UnkMoveTransition_l9b0d24(*reinterpret_cast<const UnkDesc16_l9b0d24*>(&g_unk_710164b958),
                                    *reinterpret_cast<const UnkTrackBlend*>(&g_unk_7172769740),
                                    UnkAll_SpitSend().value) {}
};
static_assert(sizeof(UnkMoveTransition_l9b0d24) == 0x30, "layout");

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l9b0d24 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the hang state's vtable.
struct UnkHangTransitionParams_l9a02f4 {
    void* vtable;
    UnkMoveTransition_l9b0d24 transition;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9b0d24 field_0x3c;
    u32 field_0x44;

    UnkHangTransitionParams_l9a02f4()
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), transition() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10;
    }
};
static_assert(sizeof(UnkHangTransitionParams_l9a02f4) == 0x48, "layout");

struct UnkHangVec_l9a02f4 {
    f32 x, y, z;
};

// What the update is given: the frame time and the stick's position.
struct UnkHangUpdateArgs_l9a02f4 {
    f32 dt;
    u8 pad_0x4[0xc];
    f32 field_0x10;
    u8 pad_0x14[0xc];
    f32 field_0x20;
    u8 pad_0x24[0xc];
    f32 field_0x30;
};

struct UnkHangTunable_l9a02f4 {
    u8 pad_0x0[0x22];
    bool allow_pre_input_climb;  // 0x22
    u8 pad_0x23;
    f32 ignore_fast_climb_time;  // 0x24
};
extern UnkHangTunable_l9a02f4 g_unk_717273bf50;

struct UnkHangAimLimits_l9a02f4 {
    u8 pad_0x0[0xbc];
    f32 hang_angle;  // 0xbc
};

struct UnkHangIdTable_l9a02f4 {
    u8 pad_0x0[0x12f0];
    base::global::CStrId field_0x12f0;
};

struct UnkHangGrabMode_l9a02f4 {
    u8 pad_0x0[0x10];
    u32 value;  // 0x10
};

struct UnkHangGrab_l9a02f4 {
    u8 pad_0x0[0x50];
    UnkHangGrabMode_l9a02f4* mode;  // 0x50
    u8 pad_0x58[0x308];
    u8 busy;  // 0x360

    bool InMode(u32 value) const { return mode && mode->value == value; }
};

struct UnkHangGun_l9a02f4 {
    u8 pad_0x0[0x130];
    u8 field_0x130;
};

struct UnkHangInput_l9a02f4 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
    f32 z;  // 0x9f4
};

struct UnkHangOwner_l9a02f4 {
    u8 pad_0x0[0x1d8];
    UnkHangInput_l9a02f4* input;  // 0x1d8
    u8 pad_0x1e0[0x40];
    UnkAnimationComponent* anim;  // 0x220
    u8 pad_0x228[0x80];
    UnkHangGun_l9a02f4* gun;  // 0x2a8
    UnkHangGrab_l9a02f4* grab;  // 0x2b0
};

struct UnkHangLedgeShape_l9a02f4 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkHangMovement_l9a02f4;
struct UnkHangMovementVtable_l9a02f4 {
    void* pad_0x0[119];
    bool (*vf_0x3b8)(UnkHangMovement_l9a02f4* self);
};

struct UnkHangMovement_l9a02f4 {
    UnkHangMovementVtable_l9a02f4* vtable;
    u8 pad_0x8[0x3b0];
    UnkHangLedgeShape_l9a02f4* field_0x3b8;
    UnkHangLedgeShape_l9a02f4* field_0x3c0;
    u8 pad_0x3c8[0x8];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x5368 - 0x3d4];
    f32 field_0x5368;

    void* Shape() const {
        UnkHangLedgeShape_l9a02f4* shape = field_0x3c0;
        if (!shape)
            shape = field_0x3b8;
        return shape ? shape->field_0x158 : nullptr;
    }
};

bool fn_71009eaf78(UnkHangMovement_l9a02f4* self, const u64& key, void* shape, u32 id,
                   const UnkHangVec_l9a02f4& pos, void* out);

struct UnkHangTarget_l9a02f4 {
    u8 pad_0x0[0xa4];
    u32 state;  // 0xa4
};

struct UnkHangLedgeObject_l9a02f4 {
    u8 pad_0x0[0x10];
    void* owner;  // 0x10
};

struct UnkHangState_l9a02f4;
struct UnkHangStateVtable_l9a02f4 {
    void* pad_0x0[19];
    void (*vf_0x98)(UnkHangState_l9a02f4* self);
};

struct UnkHangState_l9a02f4 {
    UnkHangStateVtable_l9a02f4* vtable;
    UnkHangTarget_l9a02f4* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkHangOwner_l9a02f4* owner;  // 0x30
    UnkHangMovement_l9a02f4* movement;  // 0x38
    u8 pad_0x40[0x168];
    f32 facing;  // 0x1a8
    u8 pad_0x1ac[0xc];
    UnkHangLedgeObject_l9a02f4* ledge;  // 0x1b8
    bool field_0x1c0;
    u8 pad_0x1c1[3];
    f32 time;  // 0x1c4
    u8 pad_0x1c8[8];
    bool moved_x;  // 0x1d0
    bool moved_y;  // 0x1d1
    u8 pad_0x1d2[0xa];
    bool grab_moved_x;  // 0x1dc
    bool grab_moved_y;  // 0x1dd
};
static_assert(__builtin_offsetof(UnkHangState_l9a02f4, time) == 0x1c4, "layout");
static_assert(__builtin_offsetof(UnkHangState_l9a02f4, grab_moved_x) == 0x1dc, "layout");

void fn_71009a0984(UnkHangState_l9a02f4* self);
void fn_71009a0f30(UnkHangState_l9a02f4* self, void* arg);

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

// Whether the stick points far enough away from the ledge to jump off it.
static inline bool PointsAway(UnkHangState_l9a02f4* self, f32 x, f32 y, f32 limit) {
    return fn_7100342ee4(2, x, y) || (atan2f(y, fabsf(x)) > limit && Sign(x) != Sign(self->facing));
}

// Whether the owner may leave the hang: the movement allows it, the grab is held and no ignore track plays.
static bool CanLeave(UnkHangState_l9a02f4* self) {
    if (self->movement->vtable->vf_0x3b8(self->movement))
        return false;
    UnkHangOwner_l9a02f4* owner = self->owner;
    if (!owner)
        return false;
    UnkHangGrab_l9a02f4* grab = owner->grab;
    if (!grab || grab->InMode(2) || grab->busy)
        return false;
    UnkAnimationComponent* anim = owner->anim;
    if (!anim || fn_710117b348(anim, CCharClassIgnoreClimbTrack::refl_GetClass()))
        return false;
    UnkHangGun_l9a02f4* gun = self->owner->gun;
    if (gun && gun->field_0x130 && grab->InMode(3))
        return false;
    return true;
}

// Jumps off before the climb is over, unless a track forbids it.
static void JumpOffEarly(UnkHangState_l9a02f4* self, void* arg, UnkAnimationComponent* anim, f32 x, f32 y, f32 z) {
    if (fn_710117b348(anim, CCharClassAllowEarlyJumpOverHangTrack::refl_GetClass()))
        return;
    f32 limit = reinterpret_cast<const UnkHangAimLimits_l9a02f4&>(g_unk_71726b1438).hang_angle;
    if (!(z > 0.2f))
        return;
    if (PointsAway(self, x, y, limit) && CanLeave(self))
        fn_71009a0f30(self, arg);
}

static void StopMovement(UnkHangMovement_l9a02f4* movement) {
    UnkHangVec_l9a02f4 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&zero), true);
}

void fn_71009a02f4(void* object, void* arg) {
    fn_71009b0d24(object, arg);
    UnkHangState_l9a02f4* self = static_cast<UnkHangState_l9a02f4*>(object);
    const UnkHangUpdateArgs_l9a02f4* args = static_cast<const UnkHangUpdateArgs_l9a02f4*>(arg);
    self->time = args->dt + self->time;

    UnkHangOwner_l9a02f4* owner = self->owner;
    if (!owner)
        return;
    UnkHangGrab_l9a02f4* grab = owner->grab;
    UnkAnimationComponent* anim = owner->anim;
    if (!grab || !anim)
        return;

    fn_71009a0104(reinterpret_cast<UnkSamusHangState3_ovb0041*>(self));
    if (!fn_71009e12d0(self->movement)) {
        if (self->target->state == 0xf) {
            UnkHangTransitionParams_l9a02f4 params;
            fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->target),
                          reinterpret_cast<UnkAirRequest_B71a6*>(&params));
        }
        return;
    }
    if (self->field_0x1c0 || !self->ledge || !self->ledge->owner) {
        StopMovement(self->movement);
        fn_71009a0984(self);
        return;
    }
    StopMovement(self->movement);
    fn_71009a0c80(reinterpret_cast<UnkHangParams_l9a0c80*>(self));

    f32 x, y, z;
    if (UnkHangInput_l9a02f4* input = self->owner->input) {
        x = input->x;
        y = input->y;
        z = input->z;
    } else {
        z = 0.0f;
        y = z;
        x = z;
    }

    if (self->grab_moved_x && self->grab_moved_y) {
        UnkHangMovement_l9a02f4* movement = self->movement;
        const UnkHangIdTable_l9a02f4& table = reinterpret_cast<const UnkHangIdTable_l9a02f4&>(GameManagerIdTable());
        bool ready = fn_71009eaf78(movement, table.field_0x12f0.data->Key(), self->movement->Shape(),
                                   self->movement->field_0x3d0,
                                   UnkHangVec_l9a02f4{args->field_0x10, args->field_0x20, args->field_0x30},
                                   nullptr);
        if (g_unk_717273bf50.allow_pre_input_climb || ready) {
            f32 since = self->movement->field_0x5368;
            if (since < 0.0f || since > g_unk_717273bf50.ignore_fast_climb_time)
                JumpOffEarly(self, arg, anim, x, y, z);
        }
        if (z > 0.2f && fn_7100342ee4(6, x, y) && CanLeave(self))
            self->vtable->vf_0x98(self);
    }

    if (!self->moved_x || !self->moved_y || !self->grab_moved_x || !self->grab_moved_y)
        return;
    if (!CanLeave(self))
        return;
    f32 limit = reinterpret_cast<const UnkHangAimLimits_l9a02f4&>(g_unk_71726b1438).hang_angle;
    if (!(z > 0.2f))
        return;
    if (PointsAway(self, x, y, limit)) {
        fn_71009a0f30(self, arg);
        return;
    }
    if (fn_7100342ee4(6, x, y)) {
        fn_710034eaa8(reinterpret_cast<char*>(grab), 5);
        self->vtable->vf_0x98(self);
    }
}

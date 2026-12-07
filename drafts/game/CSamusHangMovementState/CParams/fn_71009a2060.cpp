// CSamusHangMovementState::CParams' unit (tools/tu_map.py unit 1463): the hang state's step. Pushing away
// from the wall drops Samus (or turns her round the ledge), pushing up climbs, else a jump off the ledge.
// Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "game/AnimTime.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkSamusInputMovement.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassAllowEarlyJumpOverHangTrack.h"
#include "reflected/CCharClassIgnoreClimbTrack.h"
#include "types.h"

extern ActionBlendTime g_action_blend_time_default;
struct UnkSamusMovement_l9e13b4;
struct UnkMoveState_l9788f4;
struct UnkMoveSource_l9788f4;
struct UnkSamusInputMovement;
struct UnkSamusInputSample;

struct UnkHangDesc_l9a2060 {
    u64 words[2];
};

struct UnkHangBlend_l9a2060 {
    u32 a, b, c;
};

struct UnkHangTrackParams_l9a2060 {
    s64 id;
    UnkHangDesc_l9a2060 desc;    // 0x8
    UnkHangBlend_l9a2060 blend;  // 0x18
    u32 flags;                   // 0x24
    u32 mask;                    // 0x28

    UnkHangTrackParams_l9a2060(UnkHangDesc_l9a2060 d, UnkHangBlend_l9a2060 b, u32 mask_)
        : id(-1), desc(d), blend(b), flags(0), mask(mask_) {}
};

struct UnkHangRequestBase_l9a2060 {
    void* vtable;
    UnkHangRequestBase_l9a2060() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkHangSpeed_l9a2060 {
    u32 x;
    u32 y;
};

struct UnkHangRequest_l9a2060 : UnkHangRequestBase_l9a2060 {
    UnkHangTrackParams_l9a2060 params;  // 0x8
    u32 mode;                           // 0x38
    UnkHangSpeed_l9a2060 speed;         // 0x3c
    u32 field_0x44;

    UnkHangRequest_l9a2060(const UnkHangDesc_l9a2060& d, const UnkHangBlend_l9a2060& b)
        : params(d, b, UnkAll_SpitSend().value) {
        mode = 3;
        speed = UnkHangSpeed_l9a2060();
        field_0x44 = 0;
        vtable = g_unk_7101a22ce8 + 0x10;
    }
};
static_assert(__builtin_offsetof(UnkHangRequest_l9a2060, mode) == 0x38, "layout");

struct UnkHangInput_l9a2060 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;
    f32 z;
};

struct UnkHangLedgeInfo_l9a2060 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkHangLedge_l9a2060 {
    u8 pad_0x0[0x50];
    UnkHangLedgeInfo_l9a2060* info;  // 0x50
    u8 pad_0x58[0x360 - 0x58];
    bool field_0x360;
};

struct UnkHangClimbFlags_l9a2060 {
    u8 pad_0x0[0x130];
    bool field_0x130;
};

struct UnkHangOwner_l9a2060;
struct UnkHangOwnerVtable_l9a2060 {
    void* pad_0x0[0xd8 / 8];
    void (*SetRotation)(UnkHangOwner_l9a2060* self, base::math::CVector3D* angles, bool now);  // 0xd8
};

struct UnkHangOwner_l9a2060 {
    UnkHangOwnerVtable_l9a2060* vtable;
    u8 pad_0x8[0x1d8 - 0x8];
    UnkHangInput_l9a2060* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkHangClimbFlags_l9a2060* climb;  // 0x2a8
    UnkHangLedge_l9a2060* ledge;       // 0x2b0
};

struct UnkHangMovement_l9a2060;
struct UnkHangMovementVtable_l9a2060 {
    void* pad_0x0[0x3b8 / 8];
    bool (*IsBusy)(UnkHangMovement_l9a2060* self);  // 0x3b8
};

struct UnkHangMovement_l9a2060 {
    UnkHangMovementVtable_l9a2060* vtable;
    u8 pad_0x8[0x40 - 0x8];
    f32 field_0x40;
    u8 pad_0x44[0x7c - 0x44];
    f32 field_0x7c;
    u8 pad_0x80[0x1d8 - 0x80];
    u32 field_0x1d8;
    u32 field_0x1dc;
    u32 field_0x1e0;
    u8 pad_0x1e4[0x3cc - 0x1e4];
    u32 field_0x3cc;
    u8 pad_0x3d0[0x7e4 - 0x3d0];
    bool field_0x7e4;
};

struct UnkHangVec2_l9a2060 {
    f32 x, y;
};

struct UnkHangLink_l9a2060 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkHangState_l9a2060 {
    u8 pad_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkHangOwner_l9a2060* owner;        // 0x30
    UnkHangMovement_l9a2060* movement;  // 0x38
    u8 pad_0x40[0x19c - 0x40];
    UnkHangVec2_l9a2060 anchor;  // 0x19c
    u8 pad_0x1a4[0x4];
    base::math::CVector3D direction;  // 0x1a8
    u8 pad_0x1b4[0x4];
    UnkHangLink_l9a2060* link;  // 0x1b8
    bool field_0x1c0;
};
static_assert(__builtin_offsetof(UnkHangState_l9a2060, link) == 0x1b8, "layout");

// The ledge box fn_7100d5c518 tests: a start, an end and the size between them.
struct UnkHangBox_l9a2060 {
    UnkHangVec2_l9a2060 start;
    UnkHangVec2_l9a2060 end;
    UnkHangVec2_l9a2060 size;
};

// The climb move fn_71009788f4 sets up (an UnkMoveState_l9788f4).
struct UnkHangClimb_l9a2060 {
    u32 words[0x118 / 4];
};

// Bytes at +0xc4 and +0xc6 of the game manager.
struct UnkHangGameMode_l9a2060 {
    bool enabled;  // 0xc4
    u8 pad_0x1;
    bool field_0x2;  // 0xc6
};

bool fn_71009e9bb8(UnkSamusMovement_l9e13b4* self);
bool fn_71009e9fe0(UnkHangMovement_l9a2060* movement);
bool fn_7100342ee4(u32 region, f32 x, f32 y);
void fn_71009a0984(UnkHangState_l9a2060* self);
bool fn_710099f3e0(void* tracker, u32* mask, UnkHangVec2_l9a2060* anchor, base::math::CVector3D* direction);
void fn_71009788f4(UnkMoveState_l9788f4* self, f32 weight, const UnkMoveSource_l9788f4* source);
bool fn_71009a0f30(UnkHangState_l9a2060* self, UnkHangClimb_l9a2060* climb);
void fn_7100978f18(UnkHangClimb_l9a2060* climb, UnkHangOwner_l9a2060* owner);
void fn_71009ebdfc(UnkHangMovement_l9a2060* movement, f32 delay);
// Direction to rotation angles (game/UnkTU54.h takes it by value; the call here passes the field's address).
base::math::CVector3D fn_710007a7f0(const base::math::CVector3D& dir);

// The owner has its animation and its ledge.
static inline bool Ready(const UnkHangOwner_l9a2060& owner) {
    return (owner.animation != nullptr) & (owner.ledge != nullptr);
}

static inline const UnkHangGameMode_l9a2060& Mode(UnkGameManager* gm) {
    return reinterpret_cast<const UnkHangGameMode_l9a2060&>(gm->field_0xc4);
}

static inline bool ModeOn(UnkGameManager* gm) {
    return (gm->field_0xc8 != 0 || gm->field_0x10c) && Mode(gm).enabled;
}

// Whether the game runs in the mode that keeps the short delay.
static inline bool ShortDelay(UnkGameManager* gm) {
    if (ModeOn(gm))
        return Mode(gm).field_0x2;
    return true;
}

static inline f32 Delay(UnkGameManager* gm) {
    return ModeOn(gm) ? (Mode(gm).field_0x2 ? 0.2f : 0.3f) : 0.2f;
}

static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

void fn_71009a2060(UnkHangState_l9a2060* self) {
    UnkHangOwner_l9a2060* owner = self->owner;
    if (!owner || !Ready(*owner))
        return;
    if (!self->movement || self->movement->vtable->IsBusy(self->movement))
        return;

    f32 x, y, z;
    if (UnkHangInput_l9a2060* input = self->owner->input) {
        x = input->x;
        y = input->y;
        z = input->z;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }

    base::math::CVector3D angles = fn_710007a7f0(self->direction);
    bool linked = !self->field_0x1c0 && self->link && self->link->field_0x10;
    f32 pushX = Sign(self->movement->field_0x40);
    f32 facing = Sign(self->direction.x);
    bool earlyJump = fn_710117b348(self->owner->animation, CCharClassAllowEarlyJumpOverHangTrack::refl_GetClass());
    bool canJump = fn_71009e9bb8(reinterpret_cast<UnkSamusMovement_l9e13b4*>(self->movement));

    bool climb = false;
    if (!self->movement->vtable->IsBusy(self->movement) && self->owner) {
        UnkHangLedge_l9a2060* ledge = self->owner->ledge;
        if (ledge && !(ledge->info && ledge->info->kind == 2) && !ledge->field_0x360) {
            UnkAnimationComponent* animation = self->owner->animation;
            if (animation && !fn_710117b348(animation, CCharClassIgnoreClimbTrack::refl_GetClass())) {
                UnkHangClimbFlags_l9a2060* flags = self->owner->climb;
                if (!(flags && flags->field_0x130 && ledge->info && ledge->info->kind == 3))
                    climb = true;
            }
        }
    }
    bool turn = fn_71009e9fe0(self->movement);

    if (linked) {
        f32 hold = self->movement->field_0x7c;
        if (!(z > 0.2f && fn_7100342ee4(6, x, y))) {
            UnkHangRequest_l9a2060 req(reinterpret_cast<const UnkHangDesc_l9a2060&>(g_action_blend_time_default),
                                       reinterpret_cast<const UnkHangBlend_l9a2060&>(g_anim_time_ref_start));
            if (pushX == facing) {
                bool held = hold != 0.0f;
                if (!(held & canJump))
                    return;
                if (self->movement->field_0x7e4) {
                    req.params.id = GameManagerIdTable().field_0x1570.data->Key();
                } else if (turn) {
                    // Slot 0x21a0 of the table, not named in its header yet.
                    req.params.id = reinterpret_cast<const base::global::CStrId&>(
                                        GameManagerIdTable().pad_0x20f8[0x21a0 - 0x20f8])
                                        .data->Key();
                } else {
                    req.params.id = GameManagerIdTable().field_0xff8.data->Key();
                    req.params.desc = reinterpret_cast<const UnkHangDesc_l9a2060&>(g_action_blend_time_zero);
                }
            } else {
                UnkGameManager* gm = g_unk_7101d47310;
                bool shortDelay = ShortDelay(gm);
                u32 layers = self->movement->field_0x3cc;
                u32 query = layers;
                void* tracker = gm->field_0x608 ? gm->field_0x608->field_0x820 : nullptr;
                // 0: the ledge was not tested, 1: it is free, 2: something holds it.
                int ledge = 0;
                if (earlyJump && canJump && turn) {
                    if (hold != 0.0f && shortDelay && tracker)
                        ledge = fn_710099f3e0(tracker, &query, &self->anchor, &self->direction) ? 2 : 1;
                }
                if (ledge == 0 || ledge == 2) {
                    if (climb) {
                        UnkHangClimb_l9a2060 move;
                        fn_71009788f4(reinterpret_cast<UnkMoveState_l9788f4*>(&move), 0.0f,
                                      reinterpret_cast<const UnkMoveSource_l9788f4*>(self->owner));
                        if (fn_71009a0f30(self, &move)) {
                            fn_7100978f18(&move, self->owner);
                            return;
                        }
                    }
                    if (ledge != 2)
                        return;
                }
                UnkHangBox_l9a2060 box;
                box.start.x = self->anchor.x + 0.0f;
                box.start.y = self->anchor.y + 50.0f;
                box.end.x = box.start.x;
                box.end.y = box.start.y + 50.1f;
                box.size.x = box.end.x - box.start.x;
                box.size.y = box.end.y - box.start.y;
                if (fn_7100d5c518(reinterpret_cast<UnkTree*>(tracker), layers, reinterpret_cast<const UnkBox*>(&box),
                                  nullptr, 2))
                    return;
                angles.x = -angles.x;
                angles.y = -angles.y;
                angles.z = -angles.z;
                req.params.id = 0x6c06b5983f224406;
            }
            req.mode = 1;
            UnkHangMovement_l9a2060* movement = self->movement;
            req.speed.x = movement->field_0x1d8;
            req.speed.y = movement->field_0x1dc;
            req.field_0x44 = movement->field_0x1e0;
            UnkHangSpeed_l9a2060 sample = UnkHangSpeed_l9a2060();
            fn_71009ecf34(reinterpret_cast<UnkSamusInputMovement*>(movement),
                          reinterpret_cast<UnkSamusInputSample*>(&sample), true);
            if (self->movement->field_0x7c >= 0.5f)
                req.speed.x = sample.x;
            req.speed.y = sample.y;
            self->owner->vtable->SetRotation(self->owner, &angles, true);
            fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
            fn_71009ebdfc(self->movement, 0.2f);
            return;
        }
    }

    if (earlyJump || !canJump)
        return;
    fn_71009a0984(self);
    f32 delay = Delay(g_unk_7101d47310);
    fn_71009ebdfc(self->movement, delay);
}

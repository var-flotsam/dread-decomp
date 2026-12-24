// CSamusHangMovementState::CParams' unit (tools/tu_map.py unit 1463): the hang state's jump. Without a wall to hold
// on to Samus drops; pushing towards it they climb or jump over the ledge when there is room, else they jump off it.
// Names and layouts are placeholders.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSamusInputMovement.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "reflected/CCharClassAllowEarlyJumpOverHangTrack.h"
#include "reflected/CCharClassIgnoreClimbTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMoveState_l9788f4;
struct UnkMoveSource_l9788f4;
struct UnkHangState_l9a0984;
struct UnkHangState_l9a2060;
struct UnkHangMovement_l9a2060;
struct UnkHangState_l9a02f4;
struct UnkHangUpdate_l9a02f4;
struct UnkMagnetMovement_l9a8ba4;

bool fn_71009e9fe0(UnkMagnetMovement_l9a8ba4* movement);
bool fn_7100342ee4(u32 region, f32 x, f32 y);
void fn_71009a0984(UnkHangState_l9a0984* self);
bool fn_710099f3e0(UnkTree* tree, const u32* mask, const CVector2D* pos, const CVector3D* normal);
void fn_71009788f4(UnkMoveState_l9788f4* self, f32 weight, const UnkMoveSource_l9788f4* source);
bool fn_71009a0f30(UnkHangState_l9a02f4* self, UnkHangUpdate_l9a02f4* climb);
void fn_7100978f18(void* source, void* target);
void fn_71009ebdfc(UnkMagnetMovement_l9a8ba4* movement, f32 delay);

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkHangJumpParams_l9a2060 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    Vector3 speed;                // 0x3c

    explicit UnkHangJumpParams_l9a2060(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3),
          speed(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkHangJumpParams_l9a2060) == 0x48, "layout");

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
    void (*SetRotation)(UnkHangOwner_l9a2060* self, const Vector3* angles, bool now);  // 0xd8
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

    bool IsReady() const { return (animation != nullptr) & (ledge != nullptr); }
};
static_assert(__builtin_offsetof(UnkHangOwner_l9a2060, ledge) == 0x2b0, "layout");

struct UnkHangMovementVtable_l9a2060 {
    void* pad_0x0[0x3b8 / 8];
    bool (*IsBusy)(UnkHangMovement_l9a2060* self);  // 0x3b8
};

struct UnkHangMovement_l9a2060 {
    UnkHangMovementVtable_l9a2060* vtable;
    u8 pad_0x8[0x40 - 0x8];
    f32 push;  // 0x40
    u8 pad_0x44[0x7c - 0x44];
    f32 hold;  // 0x7c
    u8 pad_0x80[0x1d8 - 0x80];
    Vector3 speed;  // 0x1d8
    u8 pad_0x1e4[0x3cc - 0x1e4];
    u32 mask;  // 0x3cc
    u8 pad_0x3d0[0x7e4 - 0x3d0];
    bool stealth;  // 0x7e4
};
static_assert(__builtin_offsetof(UnkHangMovement_l9a2060, stealth) == 0x7e4, "layout");

struct UnkHangLink_l9a2060 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkHangState_l9a2060 {
    u8 pad_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkHangOwner_l9a2060* owner;        // 0x30
    UnkHangMovement_l9a2060* movement;  // 0x38
    u8 pad_0x40[0x19c - 0x40];
    CVector2D anchor;  // 0x19c
    u8 pad_0x1a4[0x4];
    CVector3D direction;  // 0x1a8
    u8 pad_0x1b4[0x4];
    UnkHangLink_l9a2060* link;  // 0x1b8
    bool released;              // 0x1c0
};
static_assert(__builtin_offsetof(UnkHangState_l9a2060, link) == 0x1b8, "layout");

// A segment query: start, end and the vector between them.
struct UnkHangSegment_l9a2060 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHangSegment_l9a2060(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The pose fn_71009788f4 sets up (an UnkMoveState_l9788f4).
struct UnkHangPose_l9a2060 {
    u32 words[0x118 / 4];
};

// Bytes at +0xc4 of the game manager.
struct UnkHangGameMode_l9a2060 {
    bool enabled;  // 0xc4
    u8 pad_0x1;
    bool short_delay;  // 0xc6
};

// What the room above the ledge leaves Samus to do.
enum UnkHangRoom_l9a2060 {
    kHangRoomUnknown = 0,
    kHangRoomJump = 1,
    kHangRoomBoth = 2,
};

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline const UnkHangGameMode_l9a2060& GameMode(const UnkGameManager* gm) {
    return reinterpret_cast<const UnkHangGameMode_l9a2060&>(gm->field_0xc4);
}

static inline bool IsGameModeOn(const UnkGameManager* gm) {
    return (gm->field_0xc8 != 0 || gm->field_0x10c) && GameMode(gm).enabled;
}

// The ids of the three jumps off a hang.
static inline const base::global::CStrId& StealthJumpId() {
    return GameManagerIdTable().field_0x1570;
}
static inline const base::global::CStrId& TurningJumpId() {
    return GameManagerIdTable().field_0x21a0;
}
static inline const base::global::CStrId& JumpId() {
    return GameManagerIdTable().field_0xff8;
}

static inline bool CanClimb(UnkHangState_l9a2060* self) {
    if (self->movement->vtable->IsBusy(self->movement))
        return false;
    UnkHangOwner_l9a2060* owner = self->owner;
    if (!owner)
        return false;
    UnkHangLedge_l9a2060* ledge = owner->ledge;
    if (!ledge || (ledge->info && ledge->info->kind == 2) || ledge->field_0x360)
        return false;
    UnkAnimationComponent* animation = owner->animation;
    if (!animation || fn_710117b348(animation, CCharClassIgnoreClimbTrack::refl_GetClass()))
        return false;
    UnkHangClimbFlags_l9a2060* flags = self->owner->climb;
    if (flags && flags->field_0x130 && ledge->info && ledge->info->kind == 3)
        return false;
    return true;
}

static inline bool CanJumpAway(f32 hold, bool can_jump) {
    return can_jump && hold != 0.0f;
}

// Picks the jump away from the wall.
static inline void ChooseJumpAway(UnkHangState_l9a2060* self, UnkHangJumpParams_l9a2060& params, bool turning) {
    if (self->movement->stealth) {
        params.request.action = StealthJumpId().data->Key();
    } else if (turning) {
        params.request.action = TurningJumpId().data->Key();
    } else {
        params.request.action = JumpId().data->Key();
        params.request.time = g_action_blend_time_zero;
    }
}

// The tree fn_710099f3e0 and fn_7100d5c518 search.
static inline UnkTree* CollisionTree(UnkGameManager* gm) {
    return gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
}

void fn_71009a2060(UnkHangState_l9a2060* self) {
    UnkHangOwner_l9a2060* owner = self->owner;
    if (!owner || !owner->IsReady())
        return;
    if (!self->movement || self->movement->vtable->IsBusy(self->movement))
        return;

    CVector3D stick;
    if (UnkHangInput_l9a2060* input = self->owner->input)
        stick = CVector3D{input->x, input->y, input->z};
    else
        stick = CVector3D{0.0f, 0.0f, 0.0f};

    // fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
    Vector3 angles = reinterpret_cast<Vector3 (*)(const CVector3D&)>(fn_710007a7f0)(self->direction);
    bool holding = !self->released && self->link && self->link->object;
    f32 push = Sign(self->movement->push);
    f32 facing = Sign(self->direction.x);
    bool early_jump = fn_710117b348(self->owner->animation, CCharClassAllowEarlyJumpOverHangTrack::refl_GetClass());
    bool can_jump = fn_71009e9bb8(reinterpret_cast<UnkSamusMovement_l9e13b4*>(self->movement));
    bool can_climb = CanClimb(self);
    bool turning = fn_71009e9fe0(reinterpret_cast<UnkMagnetMovement_l9a8ba4*>(self->movement));

    if (holding) {
        f32 hold = self->movement->hold;
        if (!(stick.z > 0.2f && fn_7100342ee4(6, stick.x, stick.y))) {
            UnkHangJumpParams_l9a2060 params(g_unk_7101a22ce8 + 0x10);
            const bool goes_over = push != facing;
            if (!goes_over && !CanJumpAway(hold, can_jump))
                return;
            if (goes_over) {
                UnkGameManager* gm = g_unk_7101d47310;
                bool allowed = true;
                if (IsGameModeOn(gm))
                    allowed = GameMode(gm).short_delay;
                u32 mask = self->movement->mask;
                u32 room_mask = mask;
                UnkTree* tree = CollisionTree(gm);
                u32 room = kHangRoomUnknown;
                bool turns_over = can_jump && turning;
                bool jumps_over = early_jump && turns_over;
                if (jumps_over) {
                    bool can_test = allowed && tree;
                    if (hold != 0.0f && can_test)
                        room = fn_710099f3e0(tree, &room_mask, &self->anchor, &self->direction) ? kHangRoomBoth
                                                                                                : kHangRoomJump;
                }
                if (room == kHangRoomUnknown || room == kHangRoomBoth) {
                    if (can_climb) {
                        UnkHangPose_l9a2060 pose;
                        fn_71009788f4(reinterpret_cast<UnkMoveState_l9788f4*>(&pose), 0.0f,
                                      reinterpret_cast<const UnkMoveSource_l9788f4*>(self->owner));
                        if (fn_71009a0f30(reinterpret_cast<UnkHangState_l9a02f4*>(self),
                                          reinterpret_cast<UnkHangUpdate_l9a02f4*>(&pose))) {
                            fn_7100978f18(&pose, self->owner);
                            return;
                        }
                    }
                    if (room != kHangRoomBoth)
                        return;
                } else if (room != kHangRoomJump) {
                    return;
                }
                CVector2D start = self->anchor + CVector2D{0.0f, 50.0f};
                UnkHangSegment_l9a2060 segment(start, start + CVector2D{0.0f, 50.1f});
                if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2))
                    return;
                params.request.action = 0x6c06b5983f224406;
                angles.x = -angles.x;
                angles.y = -angles.y;
                angles.z = -angles.z;
            } else {
                ChooseJumpAway(self, params, turning);
            }
            params.mode = 1;
            params.speed = self->movement->speed;
            UnkSamusInputSample sample = {};
            fn_71009ecf34(reinterpret_cast<UnkSamusInputMovement*>(self->movement), &sample, true);
            if (self->movement->hold >= 0.5f)
                params.speed.x = sample.x;
            params.speed.y = sample.y.value;
            self->owner->vtable->SetRotation(self->owner, &angles, true);
            fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
            fn_71009ebdfc(reinterpret_cast<UnkMagnetMovement_l9a8ba4*>(self->movement), 0.2f);
            return;
        }
    }

    if (early_jump || !can_jump)
        return;
    fn_71009a0984(reinterpret_cast<UnkHangState_l9a0984*>(self));
    const UnkGameManager* gm = g_unk_7101d47310;
    f32 delay = 0.2f;
    if (IsGameModeOn(gm))
        delay = GameMode(gm).short_delay ? 0.2f : 0.3f;
    fn_71009ebdfc(reinterpret_cast<UnkMagnetMovement_l9a8ba4*>(self->movement), delay);
}

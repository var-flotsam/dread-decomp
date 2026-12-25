// Unit 437 (CAimComponent): builds the animation request for the aim, by how the owner moves and by how much
// room its two probes find, and tells which kind of request it is (`kind`) and the angle to turn (`angle`).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU363.h"
#include "game/UnkTU437.h"
#include "reflected/CCharClassAnalogAimActionTrack.h"
#include "reflected/CCharClassAnalogAimTrack.h"
#include "reflected/CCharClassIgnoreAnalogWideInitTrack.h"
#include "types.h"

// Statics of this TU that aren't reconstructed: padding that puts the near distance and its guard at their original
// offsets in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
alignas(8) char unk_statics_12[0x8];
alignas(8) char unk_statics_13[0x8];
alignas(8) char unk_statics_14[0x8];
alignas(8) char unk_statics_15[0x8];
alignas(8) char unk_statics_16[0x8];
alignas(8) char unk_statics_17[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x90 bytes of statics between the near distance and its guard
void refl_UnkStaticsUse_7100346c38(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = &unk_statics_anchor;
}

struct UnkMagnetTrackState_ovb0082;
ActionInsertRequest fn_71009ac4ac(UnkMagnetTrackState_ovb0082* self);

// A probe result, constructed by fn_71002878dc and destroyed by fn_7100287954.
struct UnkProbe_l346c38 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 distance;  // 0xc

    UnkProbe_l346c38() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkProbe_l346c38() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    bool IsValid() const { return id != -1 && field_0x2 != 0xff; }
    // Whether both sides are blocked within `width`: no action has the room.
    bool IsNarrow(const UnkProbe_l346c38& other, f32 width) const {
        return IsValid() && other.IsValid() && distance < width && other.distance < width;
    }
    bool IsWithin(f32 limit) const { return IsValid() && distance < limit; }
};

// The movement's current mode.
struct UnkAimMode_l346c38 {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

struct UnkAimPlayer_l346c38 {
    void** vtable;
    u8 pad_0x8[0x2d00];
    UnkAimMode_l346c38* mode;  // 0x2d08

    // Probes the room on both sides.
    void vf_0x2e8(UnkProbe_l346c38* front, bool* front_flag, UnkProbe_l346c38* back, bool* back_flag) {
        reinterpret_cast<void (*)(UnkAimPlayer_l346c38*, UnkProbe_l346c38*, bool*, UnkProbe_l346c38*, bool*)>(
            vtable[0x2e8 / 8])(this, front, front_flag, back, back_flag);
    }
};
static_assert(__builtin_offsetof(UnkAimPlayer_l346c38, mode) == 0x2d08, "layout");

struct UnkAimMovement_l346c38 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkAimOwner_l346c38 {
    u8 pad_0x0[0x1f0];
    UnkAimMovement_l346c38* movement;  // 0x1f0
    u8 pad_0x1f8[0x10];
    UnkAimPlayer_l346c38* player;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkAimPart_l346c38 {
    void** vtable;
    bool vf_0x6a0() { return reinterpret_cast<bool (*)(UnkAimPart_l346c38*)>(vtable[0x6a0 / 8])(this); }
};

struct UnkAimTargetActor_l346c38 {
    u8 pad_0x0[0x240];
    UnkAimPart_l346c38* part;  // 0x240
};

// A counted holder of the target.
struct UnkAimHeld_l346c38 {
    u8 pad_0x0[0x10];
    UnkAimTargetActor_l346c38* actor;  // 0x10
};

struct UnkAim_l346c38 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l346c38* owner;  // 0x30
    u8 pad_0x38[0x648];
    UnkAimHeld_l346c38* target;  // 0x680
};
static_assert(__builtin_offsetof(UnkAim_l346c38, target) == 0x680, "layout");

// What fn_71003525a4 works on.
struct UnkAimTurnView_l346c38 {
    UnkAim_l346c38* aim;
    u32* kind;
    f32** angle;
};
struct UnkAimTurn_l3525a4;
bool fn_71003525a4(UnkAimTurn_l3525a4* self, ActionInsertRequest* request);

// The slots of the id table that hold the default actions.
struct UnkAimIds_l346c38 {
    u8 pad_0x0[0xcb8];
    base::global::CStrId field_0xcb8;
    u8 pad_0xcc0[0xfe0 - 0xcc0];
    base::global::CStrId field_0xfe0;
    u8 pad_0xfe8[0x12e8 - 0xfe8];
    base::global::CStrId field_0x12e8;
    u8 pad_0x12f0[0x1d90 - 0x12f0];
    base::global::CStrId field_0x1d90;
};

// A track of the owner's that names an action, and one that fills a request in.
struct UnkAimActionEntry_l346c38 {
    u8 pad_0x0[0x38];
    base::global::CStrId action;  // 0x38
};
struct UnkAimRequestTrack_l346c38 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

static inline const UnkAimIds_l346c38& AimIds_l346c38() {
    return reinterpret_cast<const UnkAimIds_l346c38&>(GameManagerIdTable());
}

static inline s64 Id_l346c38(u64 hash) {
    return static_cast<s64>(hash);
}

static inline bool Turn_l346c38(UnkAimTurnView_l346c38& turn, ActionInsertRequest& request) {
    return fn_71003525a4(reinterpret_cast<UnkAimTurn_l3525a4*>(&turn), &request);
}

// A request with its two flag sets copied one by one.
struct UnkInsertFlags_l346c38 {
    u32 bits;

    UnkInsertFlags_l346c38& operator=(const UnkInsertFlags_l346c38& other) {
        bits = other.bits;
        return *this;
    }
};
struct UnkRequest_l346c38 {
    s64 action;                         // 0x0
    ActionBlendTime time;               // 0x8
    AnimTimeRef start;                  // 0x18
    UnkInsertFlags_l346c38 insertFlags; // 0x24
    UnkInsertFlags_l346c38 mask;        // 0x28
};
static_assert(sizeof(UnkRequest_l346c38) == sizeof(ActionInsertRequest), "layout");

static inline void SetRequest_l346c38(ActionInsertRequest& request, const ActionInsertRequest& built) {
    reinterpret_cast<UnkRequest_l346c38&>(request) = reinterpret_cast<const UnkRequest_l346c38&>(built);
}

// Whether the current track keeps the action it was given.
static inline bool KeepsAction_l346c38(UnkAnimationComponent* animation) {
    return fn_710117b348(animation, CCharClassIgnoreAnalogWideInitTrack::refl_GetClass()) ||
           fn_710117b348(animation, CCharClassAnalogAimTrack::refl_GetClass());
}

// CLEANUP(steering): padding: the unit's unwritten 0x90 bytes of statics between the near distance and its guard
ActionInsertRequest fn_7100346c38(UnkAimUpdate_l351830* self_, u32* kind, u32 keep, u32* angle_) {
    UnkAim_l346c38* self = reinterpret_cast<UnkAim_l346c38*>(self_);
    f32* angle = reinterpret_cast<f32*>(angle_);
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    if (angle)
        *angle = 0.0f;

    UnkAimMovement_l346c38* movement = self->owner->movement;
    UnkAimPlayer_l346c38* player = self->owner->player;
    UnkAnimationComponent* animation = self->owner->animation;

    UnkTrackQuery query = {CCharClassAnalogAimTrack::refl_GetClass(), nullptr, -1.0f};
    if (animation)
        fn_710117b08c(animation, &query);
    if (!(keep & 1)) {
        if (query.result) {
            request.action =
                static_cast<UnkAimActionEntry_l346c38*>(fn_7101177d2c(animation, 0xf4061ff25a2163d6))->action.data->Key();
        } else {
            UnkTrackQuery action_query = {CCharClassAnalogAimActionTrack::refl_GetClass(), nullptr, -1.0f};
            if (animation)
                fn_710117b08c(animation, &action_query);
            if (action_query.result)
                reinterpret_cast<UnkAimRequestTrack_l346c38*>(action_query.result)->vf_0x18(&request);
        }
    }

    UnkAimTurnView_l346c38 turn = {self, kind, &angle};
    if (movement && movement->field_0xf9) {
        if (player && player->mode && player->mode->kind == 13) {
            *kind = 2;
            if (request.action == -1)
                SetRequest_l346c38(request,
                                   fn_71009ac4ac(reinterpret_cast<UnkMagnetTrackState_ovb0082*>(player->mode)));
        } else {
            *kind = 1;
            if (request.action == -1)
                request.action = AimIds_l346c38().field_0xfe0.data->Key();
        }
    } else if (player && fn_71009e12d0(player)) {
        *kind = 3;
        if (request.action == -1)
            request.action = AimIds_l346c38().field_0x12e8.data->Key();
    } else if (player && fn_71009e84e4(reinterpret_cast<char*>(player))) {
        *kind = 4;
        if (!Turn_l346c38(turn, request) && request.action == -1) {
            request.action = AimIds_l346c38().field_0xcb8.data->Key();
            if (!KeepsAction_l346c38(animation)) {
                request.action = Id_l346c38(0x8b31e093a8ad6574);
                UnkProbe_l346c38 front;
                UnkProbe_l346c38 back;
                player->vf_0x2e8(&front, nullptr, &back, nullptr);
                if (!back.IsNarrow(front, 132.0f)) {
                    if (back.IsWithin(72.0f))
                        request.action = Id_l346c38(0x69a2d07edf11003e);
                    else if (front.IsWithin(60.0f))
                        request.action = Id_l346c38(0x9d2ac44d3c570f83);
                }
            }
        }
    } else {
        *kind = 5;
        if (!Turn_l346c38(turn, request) && request.action == -1) {
            request.action = AimIds_l346c38().field_0x1d90.data->Key();
            if (!KeepsAction_l346c38(animation)) {
                request.action = Id_l346c38(0x98fc42bec31d9c6f);
                UnkAimTargetActor_l346c38* target = self->target ? self->target->actor : nullptr;
                if (!target || !target->part || target->part->vf_0x6a0()) {
                    UnkProbe_l346c38 front;
                    UnkProbe_l346c38 back;
                    player->vf_0x2e8(&front, nullptr, &back, nullptr);
                    f32 limit = 64.0f;
                    static f32 s_near = limit * 0.75f;
                    if (!back.IsNarrow(front, 128.0f)) {
                        if (back.IsWithin(limit)) {
                            if (back.distance < s_near)
                                request.action = Id_l346c38(0x5bc7032699674f44);
                            else
                                request.action = Id_l346c38(0x92739ca6fc445bca);
                        } else if (front.IsWithin(limit)) {
                            if (front.distance < s_near)
                                request.action = Id_l346c38(0x098a6833b887ea9b);
                            else
                                request.action = Id_l346c38(0x48685b1ada56c374);
                        }
                    }
                }
            }
        }
    }

    if (request.action == -1)
        return request;

    if (request.action == Id_l346c38(0x182a3d12989fdcbf) && self->owner->player) {
        UnkProbe_l346c38 front;
        UnkProbe_l346c38 back;
        self->owner->player->vf_0x2e8(&front, nullptr, &back, nullptr);
        if (!back.IsNarrow(front, 100.0f)) {
            if (back.IsWithin(60.0f))
                request.action = Id_l346c38(0xb3ee8895256ad4a1);
            else if (front.IsWithin(40.0f))
                request.action = Id_l346c38(0x9771f0ad6931a22d);
        }
    }
    return request;
}

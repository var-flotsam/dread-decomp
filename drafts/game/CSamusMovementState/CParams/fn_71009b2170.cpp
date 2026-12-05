// CSamusMovementState::CParams' unit: while no state change is pending, sends the state machine a request that
// the track fills in, or else picks its id from the movement's speed and flags. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CMovementComponent.h"
#include "game/CSamusMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSamusGroundState.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkPlayer;

struct UnkMoveDesc_l9b2170 {
    u64 words[2];
};

struct UnkMoveBlend_l9b2170 {
    u32 a, b, c;
};

struct UnkMoveParams_l9b2170 {
    s64 id;
    u64 desc[2];                 // 0x8
    UnkMoveBlend_l9b2170 blend;  // 0x18
    u32 flags;                   // 0x24
    u32 mask;                    // 0x28

    UnkMoveParams_l9b2170(UnkMoveDesc_l9b2170 d, UnkMoveBlend_l9b2170 b, u32 mask_)
        : id(-1), desc{d.words[0], d.words[1]}, blend(b), flags(0), mask(mask_) {}
};

struct UnkMoveRequestBase_l9b2170 {
    void* vtable;
    UnkMoveRequestBase_l9b2170() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkMoveSpeed_l9b2170 {
    f32 x;
    f32 y;
};

struct UnkMoveRequest_l9b2170 : UnkMoveRequestBase_l9b2170 {
    UnkMoveParams_l9b2170 params;  // 0x8
    u32 mode;                      // 0x38
    UnkMoveSpeed_l9b2170 speed;    // 0x3c
    u32 field_0x44;

    UnkMoveRequest_l9b2170(const UnkMoveDesc_l9b2170& d, const UnkMoveBlend_l9b2170& b)
        : params(d, b, UnkAll_SpitSend().value) {
        mode = 3;
        speed = UnkMoveSpeed_l9b2170();
        field_0x44 = 0;
        vtable = g_unk_7101a22d18 + 2;
    }
};
static_assert(__builtin_offsetof(UnkMoveRequest_l9b2170, mode) == 0x38, "layout");

struct UnkMoveTrack_l9b2170 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkMoveParams_l9b2170* params);
};

// The movement's members this function reads.
struct UnkMoveView_l9b2170 {
    u8 pad_0x0[0x7c];
    f32 field_0x7c;  // the speed that picks the id
    u8 pad_0x80[0x7e4 - 0x80];
    bool field_0x7e4;
};

// The id table's slots this function reads.
struct UnkMoveIds_l9b2170 {
    u8 pad_0x0[0xfe8];
    base::global::CStrId field_0xfe8;
    base::global::CStrId field_0xff0;
    u8 pad_0xff8[0x2190 - 0xff8];
    base::global::CStrId field_0x2190;
    base::global::CStrId field_0x2198;
};

static inline const UnkMoveIds_l9b2170& MoveIds() {
    return reinterpret_cast<const UnkMoveIds_l9b2170&>(GameManagerIdTable());
}

void fn_71009b2170(UnkSamusGroundState* self, const u32* flags) {
    if (self->machine->pending != 15)
        return;
    if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)) &&
        fn_71009e1fd4(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)))
        return;

    UnkMoveRequest_l9b2170 request(reinterpret_cast<const UnkMoveDesc_l9b2170&>(g_unk_710164b958),
                                   reinterpret_cast<const UnkMoveBlend_l9b2170&>(g_unk_7172769740));

    UnkTrackQuery query = {fn_7100d2ffa8(), nullptr, -1.0f};
    UnkAnimationComponent* animation = *reinterpret_cast<UnkAnimationComponent**>(
        reinterpret_cast<u8*>(self->owner) + 0x220);
    if (animation)
        fn_710117b08c(animation, &query);
    if (animation && query.result) {
        reinterpret_cast<UnkMoveTrack_l9b2170*>(query.result)->vf_0x18(&request.params);
    } else {
        f32 speed = reinterpret_cast<UnkMoveView_l9b2170*>(self->movement)->field_0x7c;
        UnkAbility* booster = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
        bool boosted = booster && fn_710033cf20(booster);
        bool flagged = fn_71009e75e8(reinterpret_cast<UnkFlagged*>(self->movement));
        if (!flagged) {
            if (speed > 0.0f) {
                request.params.id = MoveIds().field_0xff0.data->Key();
                request.params.flags |= 1;
            } else if (boosted) {
                request.params.id = 0xf646dbcca84b1693;
            } else {
                request.params.id = MoveIds().field_0xfe8.data->Key();
                if (reinterpret_cast<UnkMoveView_l9b2170*>(self->movement)->field_0x7e4)
                    request.params.id = 0x4383cd25a060d4e1;
                request.params.flags |= 1;
            }
        } else {
            if (speed > 0.0f)
                request.params.id = MoveIds().field_0x2198.data->Key();
            else if (boosted)
                request.params.id = 0xf646dbcca84b1693;
            else
                request.params.id = MoveIds().field_0x2190.data->Key();
            const UnkMoveDesc_l9b2170& desc = reinterpret_cast<const UnkMoveDesc_l9b2170&>(g_unk_710164b968);
            request.params.desc[0] = desc.words[0];
            request.params.desc[1] = desc.words[1];
        }
    }
    u32 own = request.params.flags;
    request.params.flags = *flags | own;
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->machine), reinterpret_cast<UnkAirRequest_B71a6*>(&request));
}

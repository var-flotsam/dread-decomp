// CSamusAnalogAimMovementState::CParams unit: after the base update, unless skipped, still moving or the target is
// not in state 15, sends a movement request that the tweak-fall track fills in: to the owner's animation while its
// +0x2b0 object is in state 2 or 3, else to the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkGroundRequestBase_l99db00 {
    void* vtable;
    UnkGroundRequestBase_l99db00() { vtable = g_unk_7101a22cb8 + 2; }
};

// The request's speed: x the facing speed.
struct UnkGroundSpeed_l99db00 {
    f32 x;
    f32 y;
};

struct UnkGroundRequest_l99db00 : UnkGroundRequestBase_l99db00 {
    ActionInsertRequest params;    // 0x8
    u32 mode;                      // 0x38
    UnkGroundSpeed_l99db00 speed;  // 0x3c
    u32 field_0x44;

    UnkGroundRequest_l99db00(const ActionBlendTime& time, const AnimTimeRef& start)
        : params(time, start, base::global::timeline::AllLayers().bits) {
        mode = 3;
        speed = UnkGroundSpeed_l99db00();
        field_0x44 = 0;
        vtable = g_unk_7101a22ce8 + 0x10;
    }
};
static_assert(__builtin_offsetof(UnkGroundRequest_l99db00, mode) == 0x38, "layout");

// The track that fills the request in.
struct UnkGroundTrack_l99db00 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* params);
};

struct UnkAimMode_l98f63c {
    u8 pad_0x0[0x10];
    u32 state;  // 0x10
};

struct UnkAimModeHolder_l98f63c {
    u8 pad_0x0[0x50];
    UnkAimMode_l98f63c* mode;  // 0x50
};

struct UnkAimOwner_l98f63c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkAimModeHolder_l98f63c* field_0x2b0;  // 0x2b0
};

struct UnkAimTarget_l98f63c {
    u8 pad_0x0[0xa4];
    u32 pending;  // 0xa4; 15: no state change pending
};

struct UnkAimMovement_l98f63c {
    u8 pad_0x0[0xf9];
    bool moving;  // 0xf9
};

struct UnkAimState_l98f63c {
    void* vtable;
    UnkAimTarget_l98f63c* target;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkAimOwner_l98f63c* owner;        // 0x30
    UnkAimMovement_l98f63c* movement;  // 0x38
};

void fn_71009b1e14(UnkAimState_l98f63c* self, bool skip);

void fn_710098f63c(UnkAimState_l98f63c* self, bool skip) {
    fn_71009b1e14(self, skip);
    if (skip || self->movement->moving || self->target->pending != 15)
        return;

    UnkGroundRequest_l99db00 request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart());
    request.params.action = GameManagerIdTable().field_0xff8.data->Key();

    UnkTrackQuery query = {fn_7100d2fa08(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    if (query.result)
        reinterpret_cast<UnkGroundTrack_l99db00*>(query.result)->vf_0x18(&request.params);

    UnkAimOwner_l98f63c* owner = self->owner;
    UnkAimMode_l98f63c* mode = owner->field_0x2b0->mode;
    if (mode && (mode->state & ~1u) == 2)
        CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(owner->animation),
                      reinterpret_cast<const UnkRequest_7101176ea8*>(&request.params), 0xf4061ff25a2163d6);
    else
        fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->target),
                      reinterpret_cast<UnkAirRequest_B71a6*>(&request));
}

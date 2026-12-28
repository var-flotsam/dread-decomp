// CSamusMovement's unit (tools/tu_map.py, unit 1501): plays the id table's action at +0x1d78 with no blend time, at once
// in state 2 and else through the state machine at +0x2cf8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::math::Vector3;

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l9f07e8 {
    u32 bits;

    explicit UnkInsertFlags_l9f07e8(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l9f07e8(const UnkInsertFlags_l9f07e8& other) = default;
    UnkInsertFlags_l9f07e8& operator=(const UnkInsertFlags_l9f07e8& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l9f07e8 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l9f07e8 insertFlags;  // 0x24
    UnkInsertFlags_l9f07e8 layers;       // 0x28

    UnkInsertRequest_l9f07e8(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l9f07e8) == sizeof(ActionInsertRequest), "layout");

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline UnkInsertRequest_l9f07e8 DefaultRequest_l9f07e8() {
    return UnkInsertRequest_l9f07e8(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l9f07e8 {
    void* vtable;
    UnkInsertRequest_l9f07e8 request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l9f07e8(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(DefaultRequest_l9f07e8()),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_l9f07e8) == 0x48, "layout");

// The params of class g_unk_7101a22d18 that ask for `request`.
static inline UnkParams_l9f07e8 ParamsFor(const UnkInsertRequest_l9f07e8& request) {
    UnkParams_l9f07e8 params(&g_unk_7101a22d18[2]);
    params.request = request;
    return params;
}

struct UnkMoveOwner_l9f07e8 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkMoveState_l9f07e8 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkMoveMachine_l9f07e8 {
    u8 pad_0x0[0x10];
    UnkMoveState_l9f07e8* current;  // 0x10

    void Request(const UnkParams_l9f07e8& params) {
        fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(this),
                      reinterpret_cast<UnkAirRequest_B71a6*>(const_cast<UnkParams_l9f07e8*>(&params)));
    }
};

struct UnkSamusMovement_l9f07e8 {
    u8 pad_0x0[0x30];
    UnkMoveOwner_l9f07e8* owner;  // 0x30
    u8 pad_0x38[0x2cf8 - 0x38];
    UnkMoveMachine_l9f07e8 machine;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9f07e8, machine) == 0x2cf8, "layout");

void fn_71009f07e8(UnkSamusMovement_l9f07e8* self) {
    UnkInsertRequest_l9f07e8 request = DefaultRequest_l9f07e8();
    request.action = GameManagerIdTable().field_0x1d78.data->Key();
    request.time = g_action_blend_time_zero;
    request.insertFlags.bits |= 2;
    UnkMoveState_l9f07e8* state = self->machine.current;
    if (state && state->id == 2) {
        CAnimationComponent_SendActionRequestRecordToTrack(
            self->owner->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
    } else {
        self->machine.Request(ParamsFor(request));
    }
}

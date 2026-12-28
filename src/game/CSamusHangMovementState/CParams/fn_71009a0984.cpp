// The difference from the original: branch B stores field_0x3c as one 64-bit store and schedules the
// transition stores differently.
// CSamusHangMovementState::CParams unit: reports the hang state's transition to its target (+0x8): while the
// owner's (+0x30) part at +0x2b0 is flagged, the params with mode 3, otherwise the params with mode 1 carrying
// two values of the movement (+0x38); the transition id depends on a movement flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "types.h"

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l9a0984() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l9a0984 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8).
struct UnkHangParams_l9a0984 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    UnkU64Align4_l9a0984 field_0x3c;
    u32 field_0x44;

    UnkHangParams_l9a0984()
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l9a0984()) {}
};
static_assert(sizeof(UnkHangParams_l9a0984) == 0x48, "layout");

// The params with mode 3 (vtable g_unk_7101a23ca8).
struct UnkHangParamsA_l9a0984 : UnkHangParams_l9a0984 {
    UnkHangParamsA_l9a0984() {
        mode = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = g_unk_7101a23ca8 + 0x10;
    }
};

// The params with the second time (vtable g_unk_7101a22ce8).
struct UnkHangParamsB_l9a0984 : UnkHangParams_l9a0984 {
    UnkHangParamsB_l9a0984() {
        vtable = g_unk_7101a22ce8 + 0x10;
        request.time = g_action_blend_time_zero;
    }
};

struct UnkHangPart_l9a0984 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

struct UnkHangOwner_l9a0984 {
    u8 pad_0x0[0x2b0];
    UnkHangPart_l9a0984* field_0x2b0;
};

struct UnkHangMovement_l9a0984 {
    u8 pad_0x0[0x1d8];
    u32 field_0x1d8;
    u8 pad_0x1dc[4];
    u32 field_0x1e0;
    u8 pad_0x1e4[0x3a8 - 0x1e4];
    bool field_0x3a8;
    u8 pad_0x3a9[0x7e4 - 0x3a9];
    bool field_0x7e4;
};

struct UnkHangState_l9a0984 {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkHangOwner_l9a0984* owner;         // 0x30
    UnkHangMovement_l9a0984* movement;   // 0x38
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71009a0984(UnkHangState_l9a0984* self) {
    if (self->owner->field_0x2b0->field_0x360) {
        UnkHangParamsA_l9a0984 params;
        params.request.action = self->movement->field_0x3a8 ? 0x0460f1244a905997 : 0x443a2422329aff27;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    } else {
        UnkHangParamsB_l9a0984 params;
        UnkHangMovement_l9a0984* movement = self->movement;
        params.request.action = movement->field_0x7e4 ? 0x2fbb52ce88cd9c73 : 0x519ba7a1e35e9102;
        params.mode = 1;
        params.field_0x3c = movement->field_0x1d8;
        params.field_0x44 = movement->field_0x1e0;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    }
}

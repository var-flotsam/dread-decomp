// CSamusFloorSlideMovementState (unit 1459): in mode 3, when the movement allows it, asks the movement
// for an action request and, if it names an action, requests the floor-slide state with it.
// Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "game/CAbilityGhostAura.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "types.h"

// The default request: no action, the default time and start, no insert flags and the all-flags mask.
static inline ActionInsertRequest DefaultRequest_l9968ec() {
    return ActionInsertRequest(-1, ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(), 0,
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_ovb0004 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkLeaveParams_l9968ec {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_ovb0004 field_0x3c;
    u32 field_0x44;

    explicit UnkLeaveParams_l9968ec(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l9968ec()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkLeaveParams_l9968ec) == 0x48, "layout");

struct UnkSamusMove_b50a5;

bool fn_71009ea3e4(UnkSamusMove_b50a5* self);
ActionInsertRequest fn_71009ed9bc(UnkSamusMove_b50a5* self, bool alternative);

struct UnkSlideState_l994394 {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x28];
    UnkSamusMove_b50a5* movement;  // 0x38
    u8 pad_0x40[0x158];
    s32 mode;  // 0x198
};
static_assert(__builtin_offsetof(UnkSlideState_l994394, mode) == 0x198, "layout");

void fn_7100994394(UnkSlideState_l994394* self) {
    if (self->mode == 3 && fn_71009ea3e4(self->movement)) {
        UnkLeaveParams_l9968ec params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
        const ActionInsertRequest request = fn_71009ed9bc(self->movement, false);
        params.request.action = request.action;
        params.request.time = request.time;
        params.request.start = request.start;
        params.request.insertFlags = request.insertFlags;
        params.request.mask = request.mask;
        if (request.action != -1) {
            fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
        }
    }
}

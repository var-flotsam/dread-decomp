#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkStateParams {
    // A 64-bit word at a 4-byte aligned offset.
    typedef u64 U64Align4 __attribute__((aligned(4)));

    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    U64Align4 field_0x3c;
    u32 field_0x44;

    // The default request: no action, the default time and start, no insert flags and the mask of all timeline
    // layers.
    static ActionInsertRequest DefaultRequest() {
        return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                   base::global::timeline::AllLayers().bits);
    }

    explicit UnkStateParams(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkStateParams) == 0x48, "UnkStateParams layout");

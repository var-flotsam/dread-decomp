#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkSplitInsertRequest.h"
#include "types.h"

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline UnkSplitInsertRequest DefaultSplitInsertRequest() {
    return UnkSplitInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                 base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_7101a22cb8 {
    // A 64-bit word at a 4-byte aligned offset.
    typedef u64 U64Align4 __attribute__((aligned(4)));

    void* vtable;
    UnkSplitInsertRequest request;  // 0x8
    u32 field_0x38;
    U64Align4 field_0x3c;
    u32 field_0x44;

    explicit UnkParams_7101a22cb8(void* derived_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultSplitInsertRequest()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_7101a22cb8) == 0x48, "UnkParams_7101a22cb8 layout");

// In the CSamusMagnetGloveMovementState::CParams unit: fn_71009aefb8 starts the looping vibration (the unit's
// file at g_unk_717273c6f0) unless the rumble the handle at +0x338 refers to is still playing and not stopping
// (+0x9d).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "game/UnkDefaultRumbleParams.h"
#include "game/UnkHandleTarget_ovb0082.h"
#include "game/UnkTU50.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::input::UnkRumbleManager;

struct UnkHandle {
    UnkHandleTarget_ovb0082* target;
    u64 serial;

    void* Get() const {
        if (target && target->serial == serial && serial != ~0ull)
            return target->target;
        return nullptr;
    }
};

struct UnkRumbleParams;
// The state's looping vibration file (in the unit's data, src/game/CSamusMagnetGloveMovementState/
// CSamusMagnetGloveMovementState_TUInit.cpp).
extern CFilePathStrId g_unk_717273c6f0 __attribute__((visibility("hidden")));

static inline UnkRumbleManager* RumbleManager() {
    if (!g_unk_7101d47348) {
        UnkRumbleManager* m = static_cast<UnkRumbleManager*>(AllocateObject(sizeof(UnkRumbleManager), 0x3f));
        fn_71000733e4(m);
        g_unk_7101d47348 = m;
    }
    return g_unk_7101d47348;
}

struct UnkMagnetRumble_ovb0082 {
    u8 pad_0x0[0x9d];
    bool field_0x9d;
};

struct UnkMagnetLoopState_ovb0082 {
    u8 pad_0x0[0x338];
    UnkHandle rumble;  // 0x338
};

static inline bool IsPlaying(const UnkHandle& h) {
    return h.Get() != g_unk_7101d586c0.Get();
}

void fn_71009aefb8(UnkMagnetLoopState_ovb0082* self) {
    if (IsPlaying(self->rumble) &&
        (!IsPlaying(self->rumble) || static_cast<UnkMagnetRumble_ovb0082*>(self->rumble.target->target)->field_0x9d))
        return;
    UnkDefaultRumbleParams params;
    params.SetPath(g_unk_717273c6f0);
    params.field_0x28 = 0.3f;
    params.field_0x10 = 0;
    self->rumble = fn_7100074354(RumbleManager(), reinterpret_cast<const UnkRumbleParams*>(&params));
}

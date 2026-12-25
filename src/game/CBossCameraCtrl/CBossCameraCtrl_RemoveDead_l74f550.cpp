// CBossCameraCtrl's unit (tools/tu_map.py, unit 1164): drops from the boss camera's target list (+0x2a0)
// every handle that is empty or whose object is gone, closing the gap each time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBossCameraCtrl.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkBossCameraTargets_l74f550 {
    WeakHandle** data;
    u32 count;
};

// The boss camera as far as this function reads it.
struct UnkBossCameraView_l74f550 {
    u8 pad_0x0[0x2a0];
    UnkBossCameraTargets_l74f550 targets;  // 0x2a0
};

static inline void Release(WeakHandle* handle) {
    if (handle && --handle->ref_count == 0)
        handle->vf_0x10();
}

// Removes the handle at `index`, moving the later ones down.
static inline void RemoveAt(UnkBossCameraTargets_l74f550& targets, u32 index) {
    if (index < targets.count) {
        Release(targets.data[index]);
        for (u64 i = index; i < targets.count - 1; ++i) {
            WeakHandle** at = &targets.data[i];
            WeakHandle* next = at[1];
            *at = nullptr;
            AssignRef(at, next);
            Release((&targets.data[i])[1]);
        }
        --targets.count;
    }
}

// Drops every handle that is empty or whose object is gone.
static inline void RemoveDead(UnkBossCameraTargets_l74f550& targets) {
    WeakHandle** it = targets.data;
    while (targets.data + targets.count != it) {
        if (*it && (*it)->target) {
            ++it;
            continue;
        }
        u32 index = static_cast<u32>(it - targets.data);
        RemoveAt(targets, index);
        it = targets.data + index;
    }
}

void fn_710074f550(UnkBossCameraCtrl_ovb0008* self) {
    RemoveDead(reinterpret_cast<UnkBossCameraView_l74f550*>(self)->targets);
}

// CSynchronizedBlockCameraCtrl unit (tools/tu_map.py, the name from reflection): keeps a weak handle to
// `target` (fn_7100d78378), or none when there is no target. Same shape as fn_710097a58c.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSyncBlockCameraTarget {
    u8 unk_0x0[0x2a0];
    WeakHandle* handle;
};

void CSynchronizedBlockCameraCtrl_SetTarget(UnkSyncBlockCameraTarget* self, UnkWeakTarget* target) {
    AssignRef(&self->handle, target ? fn_7100d78378(target) : nullptr);
}

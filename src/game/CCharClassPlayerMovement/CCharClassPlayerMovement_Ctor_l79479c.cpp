// CCharClassPlayerMovement's unit (tools/tu_map.py unit 1197): a constructor over the base (fn_710078e668):
// its own vtable, then five empty string ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCharClassCharacterMovement.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101a6f760[];

struct UnkPlayerMovementClass_l79479c {
    void** vtable;
    u8 pad_0x8[0x68];
    CStrId sFrozenStartTimeline;
    CStrId sFrozenStopTimeline;
    CStrId sFrozenGroundTimeline;
    CStrId sFrozenImpactTimeline;
    CStrId sFrozenRestoreTimeline;
};
static_assert(__builtin_offsetof(UnkPlayerMovementClass_l79479c, sFrozenRestoreTimeline) == 0x90, "layout");

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_710079479c(UnkPlayerMovementClass_l79479c* self) {
    fn_710078e668(self);
    self->vtable = reinterpret_cast<void**>(g_unk_7101a6f760 + 0x10);
    MakeEmpty(&self->sFrozenStartTimeline);
    MakeEmpty(&self->sFrozenStopTimeline);
    MakeEmpty(&self->sFrozenGroundTimeline);
    MakeEmpty(&self->sFrozenImpactTimeline);
    MakeEmpty(&self->sFrozenRestoreTimeline);
}

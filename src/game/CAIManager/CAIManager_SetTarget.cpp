// CAIManager (unit 2540 of tools/tu_map.py, the name from reflection): keeps a weak handle
// (+0xbf0) to `target` unless the handle it holds still points at something.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkAIManagerTarget {
    u8 unk_0x0[0xbf0];
    WeakHandle* handle;
};

void fn_7100daae64(UnkAIManagerTarget* self, UnkWeakTarget* target) {
    if (!target)
        return;
    if (self->handle && self->handle->target)
        return;
    AssignRef(&self->handle, fn_7100d78378(target));
}

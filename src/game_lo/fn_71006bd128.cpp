// fn_71006bd128: forgets the held handle at +0x8 when it refers to `target`, then hands a counted
// reference to the target's weak handle (fn_7100d78378) to the list at +0x10 (fn_710059cecc).
// Nothing happens for a null target. The unit has no class hint; names are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHandleList.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU852.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

static inline UnkRefPtr MakeRef(WeakHandle* handle) {
    UnkRefPtr ref;
    ref.ptr = nullptr;
    if (handle) {
        ++handle->ref_count;
        ref.ptr = handle;
    }
    return ref;
}

struct UnkTargetHolder_6bd128 {
    u8 pad_0x0[0x8];
    WeakHandle* field_0x8;
    UnkHandleList field_0x10;
};

void fn_71006bd128(UnkTargetHolder_6bd128* self, UnkWeakTarget* target) {
    if (!target)
        return;
    if (WeakHandle* held = self->field_0x8) {
        if (held->target && held->target == target)
            ResetRef(&self->field_0x8);
    }
    UnkHandleList* list = &self->field_0x10;
    fn_710059cecc(list, MakeRef(fn_7100d78378(target)));
}

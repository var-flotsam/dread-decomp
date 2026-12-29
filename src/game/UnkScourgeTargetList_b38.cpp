// The target list's unit (translation unit 1038 of data/tu_map.csv, see UnkScourgeTargetList.cpp):
// hands the weak handle of a new target to the two slots at +0x260 and +0x2d8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHandleList.h"
#include "game/UnkScourgeTargetList.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU852.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// Takes a counted reference to a weak handle (the caller drops its own).
static inline UnkRefPtr MakeRef(WeakHandle* handle) {
    UnkRefPtr ref;
    ref.ptr = nullptr;
    if (handle) {
        ++handle->ref_count;
        ref.ptr = handle;
    }
    return ref;
}

void fn_71006a21dc(char* self, UnkWeakTarget* target) {
    if (!target)
        return;
    auto* list = reinterpret_cast<UnkScourgeTargetList*>(self);
    fn_710059cecc(reinterpret_cast<UnkHandleList*>(&list->field_0x260), MakeRef(fn_7100d78378(target)));
    fn_710059cecc(reinterpret_cast<UnkHandleList*>(&list->field_0x2d8), MakeRef(fn_7100d78378(target)));
}

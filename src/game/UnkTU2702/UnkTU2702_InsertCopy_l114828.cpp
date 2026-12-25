// CAIComponent unit (tools/tu_map.py unit 2702): inserts a copy of an element at an index of the callback set
// array; at the end it appends (fn_7101114588).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallbackSetInsertCopy.h"
#include "game/UnkCallbackSetVector.h"
#include "game/UnkTU2702.h"
#include "types.h"

// CLEANUP(steering): barrier: InsertCopyBeforeEnd's barrier keeps the array pointer spilled in the move loop
void fn_7101114828(UnkCallbackSetVector* v, const UnkCallbackSetElem* value, u32 index) {
    if (index == v->count) {
        fn_7101114588(reinterpret_cast<UnkEntryVector*>(v), reinterpret_cast<const UnkEntry*>(value));
        return;
    }
    InsertCopyBeforeEnd<fn_71011143d8>(v, *value, index);
}

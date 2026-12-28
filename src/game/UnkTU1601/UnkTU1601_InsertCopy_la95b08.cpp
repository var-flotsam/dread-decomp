// UnkTU1601 (CThermalDeviceComponent's unit): inserts a copy of an element at an index of the callback set
// array; at the end it appends (fn_7100a95868).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallbackSetInsertCopy.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkTU1601.h"
#include "types.h"

// CLEANUP(steering): barrier: InsertCopyBeforeEnd's barrier keeps the array pointer spilled in the move loop
void fn_7100a95b08(UnkCallbackSetVector_7101a33fa0* v, const UnkCallbackSetElem_7101a33fa0* value, u32 index) {
    if (index == v->count) {
        fn_7100a95868(v, value);
        return;
    }
    InsertCopyBeforeEnd<fn_7100a956b8>(v, *value, index);
}

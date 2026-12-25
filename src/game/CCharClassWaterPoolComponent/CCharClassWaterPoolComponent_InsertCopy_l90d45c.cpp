// CCharClassWaterPoolComponent unit: inserts a copy of an element at an index of the callback set array; at
// the end it appends (fn_710090d1bc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkCallbackSetInsertCopy.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "types.h"

// CLEANUP(steering): barrier: InsertCopyBeforeEnd's barrier keeps the array pointer spilled in the move loop
void fn_710090d45c(UnkCallbackSetVector_7101a33fa0* v, const UnkCallbackSetElem_7101a33fa0* value, u32 index) {
    if (index == v->count) {
        fn_710090d1bc(v, value);
        return;
    }
    InsertCopyBeforeEnd<fn_710090d00c>(v, *value, index);
}

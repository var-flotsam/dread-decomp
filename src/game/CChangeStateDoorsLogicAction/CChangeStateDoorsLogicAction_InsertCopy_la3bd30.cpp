// CChangeStateDoorsLogicAction unit: inserts a copy of an element at an index of the callback set array; at
// the end it appends (fn_7100a3ba90). Inferred names, layouts and comments are unchecked unless marked.
#include "game/CChangeStateDoorsLogicAction.h"
#include "game/UnkCallbackSetInsertCopy.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "types.h"

// CLEANUP(steering): barrier: InsertCopyBeforeEnd's barrier keeps the array pointer spilled in the move loop
void fn_7100a3bd30(UnkCallbackSetVector_7101a33fa0* v, const UnkCallbackSetElem_7101a33fa0* value, u32 index) {
    if (index == v->count) {
        fn_7100a3ba90(v, value);
        return;
    }
    InsertCopyBeforeEnd<fn_7100a3b8e0>(v, *value, index);
}

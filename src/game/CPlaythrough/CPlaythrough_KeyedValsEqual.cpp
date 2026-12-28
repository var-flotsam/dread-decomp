// CPlaythrough's unit: its copy of the keyed-array equality (u64 values) a reflected collection slot
// compares two arrays with (base/UnkKeyedVals.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedVals.h"
#include "types.h"

bool fn_71002ef0e0(const UnkKeyedVals<u64>* a, const UnkKeyedVals<u64>* b) {
    return KeyedValsEqual(a, b);
}

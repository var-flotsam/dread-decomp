// CPlaythrough's unit: its copy of the keyed-array equality (u64 values) a reflected collection slot
// compares two arrays with (base/UnkKeyedVals.h). Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkKeyedVals.h"
#include "types.h"

bool fn_71002ef0e0(const UnkKeyedVals<u64>* a, const UnkKeyedVals<u64>* b) {
    return KeyedValsEqual(a, b);
}

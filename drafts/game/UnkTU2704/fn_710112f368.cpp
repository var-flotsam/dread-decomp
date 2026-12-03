// Unit 2704: move constructor of an iterator value (u32 index, reflected value) whose value is moved out of line.
// Names and layouts are placeholders.
#include "base/UnkCollectionIter.h"
#include "base/reflection.h"
#include "types.h"

struct UnkMovedReflValue_710112f368 {
    base::reflection::UnkReflValue value;

    UnkMovedReflValue_710112f368(UnkMovedReflValue_710112f368&& other) { fn_71000a179c(&value, &other.value); }
};

void fn_710112f368(void* dst, const void* src) {
    base::refl_IterValueMove<UnkMovedReflValue_710112f368, s32>(dst, src);
}

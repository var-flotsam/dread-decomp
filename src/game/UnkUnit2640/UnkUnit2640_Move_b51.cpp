// Unit 2640 (tools/tu_map.py, low confidence; no reflected class): builds a record from `other`, taking
// over its array (pointer +0x8, size and capacity +0x10/+0x14, left empty in `other`) and copying the
// rest.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"
#include "types.h"

struct UnkUnit2640Record_b51 {
    u32 field_0x0;
    base::global::CRntVector<UnkPathRecord18_b56> field_0x8;
    u64 field_0x30;
    f32 field_0x38;
    f32 field_0x3c;
    u64 field_0x40;
    u32 field_0x48;
    bool field_0x4c;

    UnkUnit2640Record_b51(UnkUnit2640Record_b51&& o) = default;
};
static_assert(sizeof(UnkUnit2640Record_b51) == 0x50, "layout");

// The signature src/reflection/class_descriptors_02.cpp declares (a type's move slot); `src` is emptied.
void fn_7100ffc538(void* dst, const void* src) {
    UnkUnit2640Record_b51* other = static_cast<UnkUnit2640Record_b51*>(const_cast<void*>(src));
    new (dst) UnkUnit2640Record_b51(static_cast<UnkUnit2640Record_b51&&>(*other));
}

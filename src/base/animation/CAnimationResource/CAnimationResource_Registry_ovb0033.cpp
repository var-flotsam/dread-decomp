// base::animation::CAnimationResource's unit (unit 11 of tools/tu_map.py): the destructor of the
// resource type registry (base/UnkResType.h): a string id, an array of 0x38-byte type descriptions
// (each destroyed by fn_7100004a44) and two arrays of string ids (base::global::CRntVector's layout),
// destroyed in reverse order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResType.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

template <class T>
struct UnkAnimArray_ovb0033 {
    T* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    ~UnkAnimArray_ovb0033() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~T();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkAnimRecord_ovb0033 {
    u8 data[0x38];

    ~UnkAnimRecord_ovb0033() {
        fn_7100004a44(reinterpret_cast<UnkResFormat*>(this));
    }
};

struct UnkAnimDesc_ovb0033 {
    UnkStrIdTwoStep name;                           // 0x0
    UnkAnimArray_ovb0033<UnkAnimRecord_ovb0033> records;  // 0x8
    UnkAnimArray_ovb0033<UnkStrIdTwoStep> ids_a;     // 0x30
    UnkAnimArray_ovb0033<UnkStrIdTwoStep> ids_b;     // 0x58

    __attribute__((always_inline)) ~UnkAnimDesc_ovb0033() {}
};
static_assert(sizeof(UnkAnimDesc_ovb0033) == 0x80, "UnkAnimDesc_ovb0033 layout");

void fn_7100004b94(void* registry) {
    static_cast<UnkAnimDesc_ovb0033*>(registry)->~UnkAnimDesc_ovb0033();
}

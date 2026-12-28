// CLightsDef's unit: reflected method that appends a default-constructed 0x60-byte element to the
// array of the object it wraps and returns the last element by reference.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflValue.h"
#include "game/CLightsDef.h"
#include "game/UnkLightsArray_b42a3.h"
#include "game/UnkTU2528.h"
#include "types.h"

struct UnkLightsOwner_da0ae8 {
    u8 pad_0x0[0x60];
    UnkLightsArray_b42a3 elements;
};

struct UnkLightsWrapper_da0ae8 {
    u8 pad_0x0[8];
    UnkLightsOwner_da0ae8* target;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
base::reflection::UnkReflValue fn_7100da0ae8(void*, UnkLightsWrapper_da0ae8* self) {
    UnkLightsArray_b42a3* array = &self->target->elements;
    u32 n = array->count + 1;
    fn_7100da1508(array, n);
    for (u32 i = array->count; i < n; ++i)
        fn_7100d9b128(&array->data[i]);
    array->count = n;
    UnkLightsElem_b42a3* end = &array->data[n];
    UnkLightsElem_b42a3* last = n != 0 ? end - 1 : end;
    base::reflection::UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, reinterpret_cast<const base::reflection::CType*>(&g_type_CLightInfo), last, true);
    return r;
}

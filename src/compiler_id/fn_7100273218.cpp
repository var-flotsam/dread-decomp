// Bounds-checked lookup of a 0x50-byte element by index.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkStruct_0x50_273218 {
    u8 unk_0x0[0x50];
};

struct UnkArray_0x50 {
    UnkStruct_0x50_273218* data;
    u32 count;
};

UnkStruct_0x50_273218* fn_7100273218(UnkArray_0x50* array, const u32* index) {
    if (*index >= array->count)
        return nullptr;
    return &array->data[*index];
}

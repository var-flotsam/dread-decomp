// Builds a typed value from an object's payload, using a global type descriptor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypeGlobals.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkPayload_11ec5c {
    u8 unk_0x0[0x8];
    void* data;
    u8 unk_0x10[0x40];
    s32 kind;
};

struct UnkHolder_11ec5c {
    u8 unk_0x0[0x8];
    UnkPayload_11ec5c* payload;
};


UnkReflValue fn_710011ec5c(void* self, const UnkHolder_11ec5c* holder) {
    UnkReflValue result;
    auto kind = holder->payload->kind;
    void* data = &holder->payload->data;
    if (kind == 2)
        data = *static_cast<void**>(data);
    result.type = nullptr;
    result.data = nullptr;
    result.alloc_flags = 2;
    fn_71000a18d4(&result, &g_type_base_spatial_CPolygon2D, data, true);
    return result;
}

// base::global::CRntFile's unit (tools/tu_map.py unit 56): a reflected function's invoker
// (fn_710007e4e8) taking a size-prefixed blob (a 32-bit length, then the bytes) and the blob's total
// size. When the length is positive and fits, the bytes are written at the file's position (room made
// by fn_710007c514) and the position moved on; it answers the bytes consumed (length + 4), or 0, as
// an 8-byte value (fn_7100010e58).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntFile.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CRntFile;
using base::reflection::CType;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_b61(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_710007e4e8(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    CRntFile* file = static_cast<CRntFile*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    const s32* blob = *static_cast<const s32* const*>(ArgPtr_b61(&a[0]));
    u64 size = *static_cast<const u64*>(ArgPtr_b61(&a[1]));
    u64 read;
    s32 length;
    if (size < 4 || (length = *blob) < 1 || size - 4 < (u64)length) {
        read = 0;
    } else {
        u64 n = length;
        const s32* src = blob + 1;
        CRntFile_Reserve(file, n, 1);
        std::memcpy(file->data + file->position, src, n);
        file->position += n;
        read = n + 4;
    }
    const CType* type = fn_7100010e58();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &read, false);
    return r;
}

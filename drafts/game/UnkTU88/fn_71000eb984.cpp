#include "types.h"
#include "base/UnkResPathVec.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/UnkPooledStrId.h"

struct UnkResObject_71000eb984 {
    u8 pad_0x0[0x8];
    base::global::StringPoolEntry* field_0x8;  // 0x8
    base::UnkPooledStrId<g_file_path_pool> field_0x10;  // 0x10
};

struct Unk2_71000eb984 {
    u8 pad_0x0[0x8];
    UnkResObject_71000eb984* field_0x8;  // 0x8
    Unk2_71000eb984* field_0x10;  // 0x10
};

struct UnkResRegistry_71000eb984 {
    u8 pad_0x0[0x10];
    base::global::CRntVector<Unk2_71000eb984*> field_0x10;  // 0x10
    u32 field_0x38;  // 0x38
    Unk2_71000eb984* field_0x40;  // 0x40
    u8 pad_0x48[0xc];
    u32 field_0x54;  // 0x54
    u32 field_0x58;  // 0x58
};

// Appends a copy of a path id, growing the list by its step; a capacity that does not grow hangs.
static inline void PushBackPathCopy(UnkResPathVec* vec, const base::UnkPooledStrId<g_file_path_pool>& value) {
    u32 n = vec->count;
    u32 old_capacity = vec->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && vec->step != 0)
        new_capacity = (n / vec->step + 1) * vec->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_7100018450(vec, new_capacity);
    n = vec->count;
    new (&vec->data[n]) base::UnkPooledStrId<g_file_path_pool>(value);
    ++vec->count;
}

// The paths of every resource of the given type in the registry's first set.
UnkResPathVec fn_71000eb984(UnkResRegistry_71000eb984* self, const base::global::CStrId* type) {
    u32 count = self->field_0x54;
    UnkResPathVec result(0xf);
    fn_7100018450(&result, count);
    Unk2_71000eb984* node = self->field_0x40;
    u32 version = self->field_0x58;
    u32 bucket = self->field_0x38;
    while (node) {
        UnkResObject_71000eb984* object = node->field_0x8;
        if (object->field_0x8 == type->data)
            PushBackPathCopy(&result, object->field_0x10);
        if (self->field_0x58 != version)
            break;
        node = node->field_0x10;
        if (!node) {
            for (++bucket; bucket < self->field_0x10.count; ++bucket) {
                node = self->field_0x10.data[bucket];
                if (node)
                    break;
            }
        }
    }
    return result;
}

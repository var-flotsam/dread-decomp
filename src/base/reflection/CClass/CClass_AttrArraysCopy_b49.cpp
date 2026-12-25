// Unit 72 (base::reflection::CClass): the copy constructor of a reflected element's attribute
// arrays (CBlackboard.h's UnkPropertyArrays holding 0x18-byte reflected values and their keys'
// string ids): fn_7100095d68. The storage is reserved (fn_7100093dd0), each value copied
// through fn_71000a18d4 (inline when its type fits in 8 bytes), then the keys copied, counting a
// use of each.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::reflection::CType;
using base::reflection::UnkReflValue;

void fn_7100095d68(UnkPropertyArrays* self, const UnkPropertyArrays* other) {
    self->ids = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100093dd0(self, other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        UnkReflValue* dst = &static_cast<UnkReflValue*>(self->values)[i];
        const UnkReflValue* src = &static_cast<const UnkReflValue*>(other->values)[i];
        dst->data = nullptr;
        dst->type = nullptr;
        dst->alloc_flags = src->alloc_flags;
        const CType* type = src->type;
        const void* value = nullptr;
        if (type)
            value = (src->by_reference == 1 || type->m_size > 8) ? src->data : src;
        fn_71000a18d4(dst, type, value, 0);
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        StringPoolEntry* data = other->ids[i].data;
        __builtin_memcpy(&self->ids[i], &data, sizeof(data));
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
}

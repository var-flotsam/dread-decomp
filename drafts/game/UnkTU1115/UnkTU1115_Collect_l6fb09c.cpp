// Unit 1115 of tools/tu_map.py: collects into a vector the values a lookup table maps the owner's
// accepted ids to (null for an id the table lacks). Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

// A flat map of u32 keys to pointers, kept as two parallel arrays.
struct UnkIdTable_l6fb09c {
    u8 pad_0x0[0x40];
    void** values;  // 0x40
    u32* keys;  // 0x48
    u32 count;  // 0x50

    void** Find(u32 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
    void*& operator[](u32 key) {
        u64 i = 0;
        for (; i < count; ++i)
            if (keys[i] == key)
                break;
        return values[i];
    }
    void* Get(u32 key) {
        void* value = nullptr;
        if (Find(key) != &values[count])
            value = (*this)[key];
        return value;
    }
};

struct UnkIdSource_l6fb09c {
    u8 pad_0x0[0x18];
    base::global::CRntVector<u32> ids;  // 0x18
    u8 pad_0x40[0x28];
    UnkIdTable_l6fb09c* table;  // 0x68
};
static_assert(__builtin_offsetof(UnkIdSource_l6fb09c, table) == 0x68, "layout");

bool fn_71006faf58(UnkIdSource_l6fb09c* self, bool flag, u32 mode, u32 id);

void fn_71006fb09c(void* source, bool flag, u32 mode, base::global::CRntVector<void*>* out) {
    UnkIdSource_l6fb09c* self = static_cast<UnkIdSource_l6fb09c*>(source);
    out->count = 0;
    GetDefaultAllocator();
    for (u32 id : self->ids) {
        if (fn_71006faf58(self, flag, mode, id))
            out->PushBack(self->table->Get(id));
    }
}

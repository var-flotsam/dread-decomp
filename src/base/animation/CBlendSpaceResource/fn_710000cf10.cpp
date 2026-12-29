// base::animation::CBlendSpaceResource: looks a reflected value up by key in the resource's own table, then
// (when asked and nothing was found) in the table of its parent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkValueEntry {
    void* stored;
    const char* type;
    u32 kind;
    u32 by_pointer;
};

struct UnkValueTable {
    UnkValueEntry* entries;
    u64* keys;
    u32 count;
};

struct UnkBlendSpaceHolder {
    char pad_0x0[0x10];
    char* parent;
    char pad_0x18[0x20];
    UnkValueTable table;
};
static_assert(__builtin_offsetof(UnkBlendSpaceHolder, table) == 0x38);

// Returns the entry for `key`, or the slot past the last entry when there is none.
static inline UnkValueEntry* FindEntry(UnkValueTable* t, const u64* key) {
    u64* keys = t->keys;
    for (u64 i = 0; i != t->count; ++i) {
        if (keys[i] == *key) return &t->entries[i];
    }
    return &t->entries[t->count];
}

static inline void ReadEntry(UnkReflValue* out, UnkValueEntry* e) {
    out->data = nullptr;
    out->type = nullptr;
    out->alloc_flags = e->kind;
    const char* type = e->type;
    const void* value;
    if (!type) {
        value = nullptr;
    } else if (e->by_pointer == 1 || reinterpret_cast<const base::reflection::CType*>(type)->m_size > 8) {
        value = e->stored;
    } else {
        value = e;
    }
    fn_71000a18d4(out, (const base::reflection::CType*)type, value, 0);
}

// NON_MATCHING(minor): two argument-register moves (x20/x21) at the top are in the other order
UnkReflValue fn_710000cf10(void* holder, const base::reflection::AttributeKey& attr_key, bool use_parent) {
    const u64* key = (const u64*)&attr_key;
    UnkBlendSpaceHolder* self = (UnkBlendSpaceHolder*)holder;
    UnkReflValue result;
    UnkValueEntry* e = FindEntry(&self->table, key);
    if (e == &self->table.entries[self->table.count]) {
        result.data = nullptr;
        result.type = nullptr;
        result.alloc_flags = 2;
        result.by_reference = 1;
    } else {
        ReadEntry(&result, e);
    }
    if (use_parent && !result.type) {
        UnkValueTable* table = (UnkValueTable*)fn_710009dd04(self->parent);
        UnkReflValue other;
        UnkValueEntry* p = FindEntry(table, key);
        if (p == &table->entries[table->count]) {
            other.data = nullptr;
            other.type = nullptr;
            other.alloc_flags = 2;
            other.by_reference = 1;
        } else {
            ReadEntry(&other, p);
        }
        fn_71000a1ba4((UnkAssignedRecord_a1ba4*)&result, (const UnkAssignedRecord_a1ba4*)&other);
        fn_71000a1c60(&other);
    }
    return result;
}

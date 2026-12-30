// Unit 151 (tools/tu_map.py): resizes an array of 0x20-byte entries (a count, then the entries from +4): new entries
// are built by fn_710014d930; entries cut off release their owned block (fn_7100083c00) and their string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkElementArray_710014d930.h"
#include "game/UnkTU180.h"
#include "game/UnkTU230.h"
#include "types.h"

using base::UnkStrIdMember;

struct UnkEntry_b0249;
struct UnkEntryArray_b0249;
void fn_710014d930(UnkEntry_b0249* entry);

void ResizeStrIdEntryArray(UnkEntryArray_b0249* array, u32 count) {
    auto* self = reinterpret_cast<UnkElementArray_710014d930*>(array);
    u32 old = self->count;
    if (old < count) {
        for (u32 i = old; i < count; ++i)
            fn_710014d930(reinterpret_cast<UnkEntry_b0249*>(&self->elements[i]));
    } else if (old > count) {
        for (u64 i = count; i < self->count; ++i) {
            UnkElement_710014d930* e = &self->elements[i];
            if (e->field_0x8) {
                fn_7100083c00(e->field_0x8);
                e->field_0x8 = nullptr;
            }
            e->id.~UnkStrIdMember();
        }
    }
    self->count = count;
}

struct __attribute__((packed)) UnkEntryHolder_b0249 {
    u8 pad_0x0[0x38];
    void* program;  // 0x38
    u8 pad_0x40[0x7cc - 0x40];
    UnkElementArray_710014d930 entries;  // 0x7cc
};

// Adds an entry for `id` with `n` zeroed floats, and looks up its uniform location in the program's state.
void fn_710014ce5c(UnkEntryHolder_b0249* self, u32 kind, const base::global::CStrId* id, u32 n) {
    UnkElement_710014d930* e =
        &reinterpret_cast<UnkElement_710014d930*>(reinterpret_cast<u8*>(self) + 0x7d0)[self->entries.count];
    fn_710014d930(reinterpret_cast<UnkEntry_b0249*>(e));
    self->entries.count = self->entries.count + 1;
    e->id = *reinterpret_cast<const base::UnkStrIdMember*>(id);
    e->field_0x14 = kind;
    e->field_0x8 = static_cast<f32*>(AllocateArray((u64)n * 4, 8));
    __builtin_memset(e->field_0x8, 0, (u64)n * 4);
    e->count = n;
    auto* state = static_cast<UnkUniformTables*>(fn_71001aa028(self->program));
    u64* location = &e->field_0x18;
    if (state) {
        base::global::StringPoolEntry* data = e->id.data;
        ++data->reads;
        data = e->id.data;
        FindUniformLocationByName(state, kind, location, data->string.data ? data->string.data : g_empty_text);
    } else {
        *location = 0;
    }
}

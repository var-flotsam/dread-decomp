// CCharClassComponent's unit (tools/tu_map.py): the empty message of a component function (two empty
// string ids, the argument array, the argument stream) and the reader of the component's functions (a
// count, then that many functions, the old ones destroyed first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkHashStream.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/ComponentFunction.h"
#include "types.h"

using base::global::CStrId;

// The empty id, the pool created first when there is none yet.
static inline void InitEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_71011ad358(ComponentMessage* self) {
    InitEmpty(&self->component);
    InitEmpty(&self->function);
    new (&self->args) base::global::CRntVector<base::reflection::CTypedValue>(5);
    fn_710007be8c(&self->stream, 0x16, nullptr);
    self->source = nullptr;
}


void fn_71011ad29c(ComponentFunction* self);
void fn_71011ad580(ComponentFunction* self);
void fn_71011ad60c(ComponentFunction* self, void* context, base::global::CRntFile* file);

struct UnkCharClassEntries_ovb0127 {
    ComponentFunction* data;
    u32 count;
};
void fn_71011ad054(UnkCharClassEntries_ovb0127* self, u32 capacity);  // grows the array to at least `capacity`

struct UnkCharClassTable_ovb0127 {
    u8 pad_0x0[0x8];
    u8 context[0x28];                     // 0x8
    UnkCharClassEntries_ovb0127 entries;  // 0x30
};

// Adds a default entry and returns it.
static inline ComponentFunction& AddEntry(UnkCharClassEntries_ovb0127* entries) {
    u32 n = entries->count + 1;
    fn_71011ad054(entries, n);
    for (u32 i = entries->count; i < n; ++i)
        fn_71011ad29c(&entries->data[i]);
    entries->count = n;
    ComponentFunction* end = &entries->data[n];
    return n ? end[-1] : *end;
}

bool fn_71011acf1c(UnkCharClassTable_ovb0127* self, base::global::CRntFile* file) {
    s32 count = 0;
    CRntFile_Read(file, &count, sizeof(count), 1);
    UnkCharClassEntries_ovb0127* entries = &self->entries;
    for (u64 i = 0; i < entries->count; ++i)
        fn_71011ad580(&entries->data[i]);
    entries->count = 0;
    fn_71011ad054(entries, count);
    for (s32 i = 0; i < count; ++i)
        fn_71011ad60c(&AddEntry(entries), self->context, file);
    return true;
}

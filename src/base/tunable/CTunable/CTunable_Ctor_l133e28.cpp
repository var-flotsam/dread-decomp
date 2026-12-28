// base::tunable::CTunable's unit: constructor of a record of three string ids (made the empty
// string, creating the pool first when there is none) and a string with inline storage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkInlineString_l133e28 {
    base::global::CRntString str;
    void** vtable;  // 0x30: the inline allocator
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;
};

struct UnkIdsInlineString_l133e28 {
    StringPoolEntry* ids[3];
    UnkInlineString_l133e28 str;  // 0x18
};
static_assert(__builtin_offsetof(UnkIdsInlineString_l133e28, str.field_0x140) == 0x158, "layout");

static inline void MakeEmpty(StringPoolEntry** id) {
    *id = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    *id = &g_string_pool->empty;
}

void fn_7100133e28(UnkIdsInlineString_l133e28* self) {
    MakeEmpty(&self->ids[0]);
    MakeEmpty(&self->ids[1]);
    MakeEmpty(&self->ids[2]);
    CRntString_InitWithAllocator(&self->str.str, reinterpret_cast<base::IAllocator*>(&self->str.vtable));
    self->str.vtable = &g_inline_string_256_allocator_vtable[2];
    self->str.field_0x138 = 0;
    self->str.field_0x140 = 0;
}

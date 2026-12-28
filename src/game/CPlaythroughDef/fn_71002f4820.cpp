// Constructor of an object that holds two string ids (left as the empty string, creating the pool
// first when there is none), an inline string at +0x18 whose storage is the sub-object at +0x48, a
// third empty-string id at +0xa0 and a growable array at +0xa8 (flags 0xf).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CPlaythroughDef.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkStorage {
    void** vtable;
    u8 pad_0x8[0x40];
    u64 field_0x48;
    u32 field_0x50;
    u8 pad_0x54[4];
    StringPoolEntry* field_0x58;
    base::global::CRntVector<void*> field_0x60;
};

struct UnkNode_2f4820 {
    void** vtable;
    StringPoolEntry* field_0x8;
    StringPoolEntry* field_0x10;
    u8 field_0x18[0x30];
    UnkStorage field_0x48;
};

void fn_71002f4820(UnkNode_2f4820* self) {
    self->vtable = g_unk_7101a22280 + 2;
    self->field_0x8 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x8 = &g_string_pool->empty;
    self->field_0x10 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x10 = &g_string_pool->empty;
    CRntString_InitWithAllocator(reinterpret_cast<base::global::CRntString*>(self->field_0x18),
                  reinterpret_cast<base::IAllocator*>(&self->field_0x48));
    self->field_0x48.vtable = g_inline_string_64_allocator_vtable + 2;
    self->field_0x48.field_0x48 = 0;
    self->field_0x48.field_0x50 = 0;
    self->field_0x48.field_0x58 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x48.field_0x58 = &g_string_pool->empty;
    new (&self->field_0x48.field_0x60) base::global::CRntVector<void*>(0xf);
}

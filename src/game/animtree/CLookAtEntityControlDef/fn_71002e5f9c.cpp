// Constructor of a three-level object (each level sets its own vtable): copies the default string
// id into the one at 0x8 and makes the ids at 0x10 and 0x40 the empty string (creating the pool
// first when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/animtree/CAnimatedNodeDef.h"
#include "game/animtree/CBoneControlDef.h"
#include "game/animtree/CLookAtEntityControlDef.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkNode_2e5f9c {
    void** vtable;
    CStrId field_0x8;
    StringPoolEntry* field_0x10;
    u8 pad_0x18[0x28];
    StringPoolEntry* field_0x40;
};

void fn_71002e5f9c(UnkNode_2e5f9c* self) {
    self->vtable = g_unk_7101a21718 + 2;
    new (&self->field_0x8) CStrId(base::global::CStrId::Empty());
    self->vtable = g_unk_7101a21af8 + 2;
    self->field_0x10 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x10 = &g_string_pool->empty;
    self->vtable = g_unk_7101a21ef0 + 2;
    self->field_0x40 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x40 = &g_string_pool->empty;
}

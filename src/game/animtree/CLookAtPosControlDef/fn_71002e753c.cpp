// Constructor of a three-level object (each level sets its own vtable): clears the words at
// 0x10..0x3f, copies the default string id into the one at 0x8 and makes the id at 0x10 the empty
// string (creating the pool first when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkPair.h"
#include "game/animtree/CAnimatedNodeDef.h"
#include "game/animtree/CBoneControlDef.h"
#include "game/animtree/CLookAtPosControlDef.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkNode_2e753c {
    void** vtable;
    CStrId sName;
    UnkPair field_0x10;
    UnkPair field_0x20;
    UnkPair field_0x30;
};

void fn_71002e753c(UnkNode_2e753c* self) {
    self->field_0x30 = UnkPair{0, 0};
    self->field_0x20 = UnkPair{0, 0};
    self->field_0x10 = UnkPair{0, 0};
    self->vtable = g_unk_7101a21718 + 2;
    new (&self->sName) CStrId(base::global::CStrId::Empty());
    self->vtable = g_unk_7101a21af8 + 2;
    self->field_0x10.field_0x0 = 0;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x10.field_0x0 = reinterpret_cast<u64>(&g_string_pool->empty);
    self->vtable = g_unk_7101a21fc8 + 2;
}

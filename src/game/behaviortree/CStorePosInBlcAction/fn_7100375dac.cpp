// Constructor of a node: runs its base constructor, sets the vtable, names one string id and leaves
// a second as the empty string.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

struct UnkNode_375dac : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    CStrId field_0x30;
    StrIdBase field_0x38;
};

extern void* g_unk_7101a254e0[];

void fn_7100375dac(UnkNode_375dac* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a254e0[2];
    new (&self->field_0x30) CStrId("", true);
    self->field_0x38.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x38.data = &g_string_pool->empty;
}

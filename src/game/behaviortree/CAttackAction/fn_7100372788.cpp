// Constructor: runs the base constructor, sets the vtable, builds an empty runtime string at 0x30,
// makes the string id at 0x60 the empty string (creating the pool first when there is none) and
// sets the 16-bit value at 0x68 to 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CAttackAction.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;

struct UnkNode_372788 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    CRntString sAttack;
    base::global::CStrId field_0x60;
    u16 field_0x68;
};

void fn_7100372788(UnkNode_372788* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a25010 + 2;
    new (&self->sAttack) CRntString("");
    self->field_0x60.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x60.data = &g_string_pool->empty;
    self->field_0x68 = 1;
}

// Constructor of a node: runs its base constructor, sets the vtable, names two string ids,
// leaves a third as the empty string and sets three flag bytes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

struct UnkNode_36dd1c : UnkBehaviorTreeNodeBase {
    CStrId field_0x30;
    CStrId field_0x38;
    StrIdBase field_0x40;
    bool bWaitAnimEnd;
    bool bWaitIfFrozen;
    bool field_0x4a;
};

extern void* g_unk_7101a24c58[];

void fn_710036dd1c(UnkNode_36dd1c* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a24c58[2];
    new (&self->field_0x30) CStrId("", true);
    new (&self->field_0x38) CStrId("", true);
    self->field_0x40.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x40.data = &g_string_pool->empty;
    self->bWaitAnimEnd = false;
    self->bWaitIfFrozen = true;
    self->field_0x4a = false;
}

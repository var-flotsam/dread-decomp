// Constructor of an object derived from fn_7100393e68's: sets its vtable, clears its members and
// makes the two string ids at +0x50 and +0x58 the empty string (creating the pool first when there
// is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkNode_37d138 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    u64 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
    u8 pad_0x48[8];
    u64 field_0x50;
    StringPoolEntry* field_0x58;
};

extern void* g_unk_7101a25b90[];

void fn_710037d138(UnkNode_37d138* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a25b90 + 2;
    self->field_0x30 = 0;
    self->field_0x38 = 0;
    self->field_0x40 = 0;
    self->field_0x50 = 0;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x50 = (u64)&g_string_pool->empty;
    self->field_0x58 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x58 = &g_string_pool->empty;
}

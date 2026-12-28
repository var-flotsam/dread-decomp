// Constructor of an object derived from fn_7100393e68's: sets its vtable, clears its members, sets a
// flag and makes the two string ids at +0x48 and +0x50 the empty string (creating the pool first
// when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkNode_38db9c : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    void* field_0x30;
    bool in_smart_link;
    bool stop_after_smart_link;
    bool turning;
    bool field_0x3b;
    u8 pad_0x3c[4];
    u32 field_0x40;
    u8 pad_0x44[4];
    u64 field_0x48;
    StringPoolEntry* field_0x50;
};

extern void* g_unk_7101a267e0[];

void fn_710038db9c(UnkNode_38db9c* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a267e0 + 2;
    self->field_0x30 = nullptr;
    self->in_smart_link = false;
    self->stop_after_smart_link = false;
    self->turning = false;
    self->field_0x3b = true;
    self->field_0x40 = 0;
    self->field_0x48 = 0;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x48 = (u64)&g_string_pool->empty;
    self->field_0x50 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x50 = &g_string_pool->empty;
}

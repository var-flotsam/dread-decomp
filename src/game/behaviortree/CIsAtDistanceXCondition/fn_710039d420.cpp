// Constructor: runs the base constructor, sets the vtable and builds two records of the same
// layout at 0x38 and 0x50: an empty string id (creating the pool first when there is none) followed
// by a cleared word and a cleared 32-bit value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkEntry_39d420 {
    StringPoolEntry* data;
    u64 field_0x8;
    u32 field_0x10;
    u8 pad_0x14[4];

    UnkEntry_39d420() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
        field_0x8 = 0;
        field_0x10 = 0;
    }
};

struct UnkNode_39d420 : UnkBehaviorTreeNode {
    UnkEntry_39d420 field_0x38;
    UnkEntry_39d420 field_0x50;
};

extern void* g_unk_7101a27d40[];

void fn_710039d420(UnkNode_39d420* self) {
    fn_71003944e8(self);
    self->vtable = g_unk_7101a27d40 + 2;
    new (&self->field_0x38) UnkEntry_39d420();
    new (&self->field_0x50) UnkEntry_39d420();
}

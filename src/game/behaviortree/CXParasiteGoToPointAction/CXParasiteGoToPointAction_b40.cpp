// behaviortree::CXParasiteGoToPointAction unit (tools/tu_map.py unit 1095): the constructor
// (fn_71006e2404). The action node's base constructor, the vtable, two empty string ids at +0x30 and
// +0x38, cleared fields from +0x44 and an array at +0x78 (allocator flags 0xf).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU1095.h"
#include "types.h"

struct UnkXParasiteGoToPointAction : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    base::global::StringPoolEntry* field_0x30;
    base::global::StringPoolEntry* field_0x38;
    u8 pad_0x40[4];
    u8 field_0x44[0x2d];
    u8 pad_0x71[3];
    u32 field_0x74;
    base::global::CRntVector<void*> field_0x78;
};

static inline void InitEmpty_xp(base::global::StringPoolEntry** id) {
    *id = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    *id = &g_string_pool->empty;
}

void fn_71006e2404(UnkXParasiteGoToPointAction* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a69e10 + 2;
    InitEmpty_xp(&self->field_0x30);
    InitEmpty_xp(&self->field_0x38);
    __builtin_memset(self->field_0x44, 0, sizeof(self->field_0x44));
    self->field_0x74 = 0;
    new (&self->field_0x78) base::global::CRntVector<void*>(0xf);
}

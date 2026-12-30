// Unit 2594: hands out an entry of the navigation state-machine pool: a free one when there is one,
// otherwise it grows the pool by a freshly built entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include <new>
#include "base/global/CRntVector.h"
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "game/CAIGotoPointNavigationState/STarget.h"
#include "game/UnkPoolEntry_lf11e48.h"
#include "game/UnkPoolHead_lf11e48.h"
#include "game/UnkStateMachinePool.h"
#include "game/UnkTU1117.h"
#include "game/UnkTU1118.h"
#include "game/UnkTU1119.h"
#include "game/UnkTU1120.h"
#include "game/UnkTU1122.h"
#include "game/UnkTU1125.h"
#include "game/UnkTU2594.h"
#include "types.h"

using base::global::CStrId;

void fn_71007032cc(UnkHandler<UnkBytes3>* self, u32 id);

void fn_7100f12504(UnkNoArg unused, UnkPoolEntry_lf11e48* entry, void* a, void* b, void* c);

static inline UnkPoolEntry_lf11e48* FindFree(UnkStateMachinePool* self) {
    for (UnkPoolEntry_lf11e48* entry : self->entries) {
        if (entry->field_0x4c)  // the entry is free
            return entry;
    }
    return nullptr;
}

// Shrinks or grows the array to n entries, the new ones null.
static inline void ResizeEntries(base::global::CRntVector<UnkPoolEntry_lf11e48*>& entries, u32 n) {
    if (entries.count < n) {
        entries.Reserve(n);
        __builtin_memset(entries.data + entries.count, 0, (u64)(n - entries.count) * sizeof(entries.data[0]));
        entries.count = n;
    } else if (entries.count > n) {
        entries.count = n;
    }
}

static inline UnkPoolEntry_lf11e48* CreateEntry() {
    UnkPoolHead_lf11e48* head = new UnkPoolHead_lf11e48();
    auto* entry = static_cast<UnkPoolEntry_lf11e48*>(AllocateObject(0x50, 4));
    entry->field_0x0 = head;
    entry->field_0x8 = nullptr;
    entry->field_0x10 = nullptr;
    entry->field_0x18 = nullptr;
    entry->field_0x20 = nullptr;
    entry->field_0x28 = nullptr;
    entry->field_0x30 = nullptr;
    entry->field_0x38 = nullptr;
    entry->field_0x40 = nullptr;
    entry->field_0x48 = 0;
    entry->field_0x4c = true;

    auto* goto_target = static_cast<UnkGotoTargetNew*>(operator new(0x38188));
    fn_7100702140(goto_target, 1);
    entry->field_0x8 = goto_target;
    auto* obj1118 = static_cast<UnkTU1118Object*>(operator new(0x12ca8));
    fn_71006fc4fc(obj1118, 2);
    entry->field_0x10 = obj1118;
    auto* obj1117 = static_cast<UnkObject1117_b0202*>(operator new(0x120));
    fn_71006fbbfc(obj1117, 3);
    entry->field_0x18 = obj1117;
    auto* obj1119 = static_cast<UnkTU1119Object*>(operator new(0x12e38));
    fn_71006ff6ec(obj1119, 4);
    entry->field_0x20 = obj1119;
    auto* obj1123 = static_cast<UnkHandler<UnkBytes3>*>(operator new(0xf0));
    fn_71007032cc(obj1123, 5);
    entry->field_0x28 = obj1123;
    auto* obj1122 = static_cast<UnkObject_l702e38*>(operator new(0xf0));
    fn_7100702e38(obj1122, 6);
    entry->field_0x30 = obj1122;
    auto* obj1120 = static_cast<UnkUnit1120Object_b69a4*>(operator new(0x381c0));
    fn_710070104c(obj1120, 7);
    entry->field_0x38 = obj1120;
    auto* obj1125 = static_cast<UnkUnit1125Object_b0187f*>(operator new(0x110));
    fn_7100703cf4(obj1125, 8);
    entry->field_0x40 = obj1125;
    return entry;
}

UnkPoolEntry_lf11e48* fn_7100f1215c(UnkStateMachinePool* self, void* a, void* b, void* c) {
    if (UnkPoolEntry_lf11e48* found = FindFree(self)) {
        --self->field_0x30;
        fn_7100f12504(UnkNoArg(), found, a, b, c);
        return found;
    }

    u32 index = self->field_0x38++;
    ResizeEntries(self->entries, index);

    char label[1024];
    sprintf(label, "pool#%s@%s%d", self->name.Text(), self->name.Text(), self->entries.count);

    UnkPoolEntry_lf11e48* entry = CreateEntry();
    fn_7100f12504(UnkNoArg(), entry, a, b, c);
    self->entries.PushBack(entry);
    u32 last = self->field_0x38 - 1;
    return self->entries.data[last];
}

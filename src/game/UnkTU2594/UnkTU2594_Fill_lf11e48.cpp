// Unit 2594: names a pool, then fills it with sixteen fresh entries, each holding the eight
// handler objects of units 1117 to 1125.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include <new>
#include "base/global/CRntVector.h"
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

void UnkStateMachinePool::SetName(const CStrId& new_name) {
    field_0x38 = 16;
    name = new_name;
    field_0x30 = 16;
    for (s32 i = 0; i < 16; i++) {
        char label[1024];
        sprintf(label, "pool#%s@%s%d", name.Text(), name.Text(), entries.count);

        UnkPoolHead_lf11e48* head = new UnkPoolHead_lf11e48();
        auto* entry = static_cast<UnkPoolEntry_lf11e48*>(AllocateObject(0x50, 4));
        entry->field_0x0 = nullptr;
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
        entry->field_0x0 = head;

        entries.PushBack(entry);
    }
}

// Unit 2594: hands out an entry of the navigation state-machine pool: a free one when there is one,
// otherwise it grows the pool by a freshly built entry. Names and layouts are placeholders.
#include <stdio.h>
#include <new>
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkStateMachinePool.h"
#include "game/UnkTU1118.h"
#include "types.h"

using base::global::CStrId;

struct UnkGotoTargetNew;
struct UnkTU1118Object;
struct UnkObject1117_b0202;
struct UnkTU1119Object;
template <class Tail>
struct UnkHandler;
struct UnkBytes3;
struct UnkObject_l702e38;
struct UnkUnit1120Object_b69a4;
struct UnkUnit1125Object_b0187f;

void fn_7100702140(UnkGotoTargetNew* self, u32 id);
void fn_71006fbbfc(UnkObject1117_b0202* self, u32 id);
void fn_71006ff6ec(UnkTU1119Object* self, u32 id);
void fn_71007032cc(UnkHandler<UnkBytes3>* self, u32 id);
void fn_7100702e38(UnkObject_l702e38* self, u32 id);
void fn_710070104c(UnkUnit1120Object_b69a4* self, u32 id);
void fn_7100703cf4(UnkUnit1125Object_b0187f* self, u32 id);

extern char g_unk_7101caa698[];

// The 0xb0-byte object each entry starts with.
struct UnkPoolHead_lf11e48 {
    void* vtable;      // 0x0
    void* field_0x8;   // 0x8
    void* field_0x10;  // 0x10
    void* field_0x18;  // 0x18
    u32 field_0x20;    // 0x20
    u8 pad_0x24[0x80];
    u32 field_0xa4;    // 0xa4
    u16 field_0xa8;    // 0xa8
    u8 pad_0xaa[6];

    UnkPoolHead_lf11e48() {
        vtable = g_unk_7101caa698 + 0x10;
        field_0x8 = nullptr;
        field_0x10 = nullptr;
        field_0x18 = nullptr;
        field_0x20 = 0;
        field_0xa4 = 9;
        field_0xa8 = 0;
    }
};
static_assert(sizeof(UnkPoolHead_lf11e48) == 0xb0, "size");

struct UnkPoolEntry_lf11e48 {
    UnkPoolHead_lf11e48* head;            // 0x0
    UnkGotoTargetNew* goto_target;        // 0x8
    UnkTU1118Object* obj1118;             // 0x10
    UnkObject1117_b0202* obj1117;         // 0x18
    UnkTU1119Object* obj1119;             // 0x20
    UnkHandler<UnkBytes3>* obj1123;       // 0x28
    UnkObject_l702e38* obj1122;           // 0x30
    UnkUnit1120Object_b69a4* obj1120;     // 0x38
    UnkUnit1125Object_b0187f* obj1125;    // 0x40
    u32 field_0x48;                       // 0x48
    bool field_0x4c;                      // 0x4c
};
static_assert(__builtin_offsetof(UnkPoolEntry_lf11e48, field_0x4c) == 0x4c, "layout");

UnkPoolEntry_lf11e48* fn_7100f12504(UnkStateMachinePool* self, UnkPoolEntry_lf11e48* entry, u64 a, u64 b, u64 c);

UnkPoolEntry_lf11e48* fn_7100f1215c(UnkStateMachinePool* self, u64 a, u64 b, u64 c) {
    UnkPoolEntry_lf11e48* found = nullptr;
    for (UnkPoolEntry_lf11e48* e : self->entries) {
        if (e->field_0x4c) {
            found = e;
            break;
        }
    }
    if (found) {
        self->field_0x30 -= 1;
        return fn_7100f12504(self, found, a, b, c);
    }

    u32 index = self->field_0x38++;
    self->entries.Resize(index);

    char label[1024];
    sprintf(label, "pool#%s@%s%d", self->name.Text(), self->name.Text(), self->entries.count);

    UnkPoolHead_lf11e48* head = new UnkPoolHead_lf11e48();
    auto* entry = static_cast<UnkPoolEntry_lf11e48*>(AllocateObject(0x50, 4));
    entry->head = nullptr;
    entry->goto_target = nullptr;
    entry->obj1118 = nullptr;
    entry->obj1117 = nullptr;
    entry->obj1119 = nullptr;
    entry->obj1123 = nullptr;
    entry->obj1122 = nullptr;
    entry->obj1120 = nullptr;
    entry->obj1125 = nullptr;
    entry->field_0x48 = 0;
    entry->field_0x4c = true;

    auto* goto_target = static_cast<UnkGotoTargetNew*>(operator new(0x38188));
    fn_7100702140(goto_target, 1);
    entry->goto_target = goto_target;
    auto* obj1118 = static_cast<UnkTU1118Object*>(operator new(0x12ca8));
    fn_71006fc4fc(obj1118, 2);
    entry->obj1118 = obj1118;
    auto* obj1117 = static_cast<UnkObject1117_b0202*>(operator new(0x120));
    fn_71006fbbfc(obj1117, 3);
    entry->obj1117 = obj1117;
    auto* obj1119 = static_cast<UnkTU1119Object*>(operator new(0x12e38));
    fn_71006ff6ec(obj1119, 4);
    entry->obj1119 = obj1119;
    auto* obj1123 = static_cast<UnkHandler<UnkBytes3>*>(operator new(0xf0));
    fn_71007032cc(obj1123, 5);
    entry->obj1123 = obj1123;
    auto* obj1122 = static_cast<UnkObject_l702e38*>(operator new(0xf0));
    fn_7100702e38(obj1122, 6);
    entry->obj1122 = obj1122;
    auto* obj1120 = static_cast<UnkUnit1120Object_b69a4*>(operator new(0x381c0));
    fn_710070104c(obj1120, 7);
    entry->obj1120 = obj1120;
    auto* obj1125 = static_cast<UnkUnit1125Object_b0187f*>(operator new(0x110));
    fn_7100703cf4(obj1125, 8);
    entry->obj1125 = obj1125;
    entry->head = head;

    fn_7100f12504(self, entry, a, b, c);
    self->entries.PushBack(entry);
    return self->entries.data[self->field_0x38 - 1];
}

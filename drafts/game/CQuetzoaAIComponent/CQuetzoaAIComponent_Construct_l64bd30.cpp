// CQuetzoaAIComponent's unit: the component's constructor. Runs the base constructor and two member
// constructors, builds two callback sets and clears its fields, then calls its own vtable slot 3.
// Names and layouts are placeholders.
#include <new>

#include "game/CBossAIComponent.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU341.h"
#include "types.h"

extern void* g_unk_7101a5a240[];
extern void* g_unk_7101a22d48[];

char* fn_7100643e98(char* p0);
char* fn_7100645370(char* p0);

// A callback set written out flat: vtable, an empty array (step 10, flags 0xf), allocator, count, owner.
struct UnkCallbackElem_l64bd30 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u32 step;
    bool field_0x1c;
    u32 flags;
    base::IAllocator* allocator;
    u32 field_0x30;
    void* field_0x38;
    u32 field_0x40;
};

struct UnkListener_l64bd30 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
};

struct UnkQuetzoaAI_l64bd30 {
    void** vtable;
    u8 pad_0x8[0x14998];
    char field_0x149a0[0x40];
    char field_0x149e0[0x40];
    u64 field_0x14a20;
    u64 field_0x14a28;
    UnkCallbackElem_l64bd30 field_0x14a30;
    UnkCallbackElem_l64bd30 field_0x14a78;
    u64 field_0x14ac0[4];
    u64 field_0x14ae0;
    u8 field_0x14ae8;
    u8 pad_0x14ae9[0xb];
    u32 field_0x14af4;
    u32 field_0x14af8;
    u32 field_0x14afc;
    UnkListener_l64bd30 field_0x14b00;
};

void fn_710064bd30(UnkQuetzoaAI_l64bd30* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a5a240 + 2;
    fn_7100643e98(self->field_0x149a0);
    fn_7100645370(self->field_0x149e0);
    self->field_0x14a20 = 0;
    self->field_0x14a28 = 0;
    UnkCallbackElem_l64bd30& a = self->field_0x14a30;
    UnkCallbackElem_l64bd30& b = self->field_0x14a78;
    a.vtable = g_unk_7101a20998 + 2;
    a.field_0x8 = 0;
    a.field_0x10 = 0;
    a.step = 10;
    a.field_0x1c = true;
    a.flags = 0xf;
    a.allocator = GetDefaultAllocator();
    a.field_0x30 = 0;
    a.field_0x38 = nullptr;
    a.field_0x40 = 0;
    a.vtable = g_unk_7101a20950 + 2;
    b.vtable = g_unk_7101a20998 + 2;
    b.field_0x8 = 0;
    b.field_0x10 = 0;
    b.step = 10;
    b.field_0x1c = true;
    b.flags = 0xf;
    b.allocator = GetDefaultAllocator();
    b.field_0x30 = 0;
    b.vtable = g_unk_7101a20950 + 2;
    b.field_0x38 = nullptr;
    b.field_0x40 = 0;
    self->field_0x14ac0[0] = 0;
    self->field_0x14ac0[1] = 0;
    self->field_0x14ac0[2] = 0;
    self->field_0x14ac0[3] = 0;
    self->field_0x14ae0 = 0;
    self->field_0x14ae8 = 0;
    self->field_0x14af4 = 0;
    self->field_0x14af8 = 0;
    self->field_0x14afc = 0;
    self->field_0x14b00.vtable = g_unk_7101a22d48 + 2;
    self->field_0x14b00.field_0x8 = 0;
    self->field_0x14b00.field_0x10 = 0;
    self->field_0x14b00.field_0x18 = 0;
    reinterpret_cast<void (*)(UnkQuetzoaAI_l64bd30*)>(self->vtable[3])(self);
}

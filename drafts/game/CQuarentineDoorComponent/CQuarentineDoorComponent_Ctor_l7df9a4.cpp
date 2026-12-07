// CQuarentineDoorComponent: its constructor. The component base, the string-id list at +0x40, its own
// vtable, default flags and values, three value holders, then the class-entry pass of CBaseObject.
// Names and layouts are placeholders.
#include "base/core/CBaseObject.h"
#include "game/CComponent.h"
#include "game/CEmmyWakeUpComponent.h"
#include "types.h"

struct UnkNode;
extern void* g_unk_7101a73188[];
extern void* g_unk_7101a733c8[];
extern void* g_unk_7101a73318[];
extern u32 g_unk_7101647778[2];

struct UnkQuarentineValueHolder_l7df9a4 {
    void** vtable;
    u64 field_0x8;
    u32 id;
    u8 pad_0x14[4];
    u64 field_0x18;
    u64 field_0x20;
    u64 field_0x28;
    u64 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkQuarentineValueHolder_l7df9a4) == 0x70, "holder size");

struct UnkQuarentineMember_l7df9a4 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
};

struct UnkQuarentineDoor_l7df9a4 {
    void** vtable;
    u8 pad_0x8[0x38];
    u8 field_0x40[0x38];
    u16 field_0x78;
    u8 field_0x7a;
    u32 times[4][2];  // 0x7c
    u8 pad_0x9c[4];
    UnkQuarentineMember_l7df9a4 member;  // 0xa0
    u8 pad_0xc8[0x7c];
    s32 field_0x144;
    u16 field_0x148;
    u8 pad_0x14a[6];
    UnkQuarentineValueHolder_l7df9a4 holders[3];  // 0x150
    u16 field_0x2a0;
};
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, times) == 0x7c, "layout");
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, member) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, field_0x144) == 0x144, "layout");
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, holders) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkQuarentineDoor_l7df9a4, field_0x2a0) == 0x2a0, "layout");

static inline void InitHolder(UnkQuarentineValueHolder_l7df9a4* holder, u32 id) {
    holder->field_0x8 = 0;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 0x100000002ull;
    holder->vtable = g_unk_7101a73318 + 2;
    holder->field_0x30 = 0;
    holder->field_0x38 = 0;
    holder->field_0x40 = 0;
    holder->field_0x48 = 0;
    holder->field_0x50 = 0;
    holder->field_0x58 = 0;
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

void fn_71007df9a4(UnkStateObject* object) {
    fn_71010c4148(object);
    UnkQuarentineDoor_l7df9a4* self = reinterpret_cast<UnkQuarentineDoor_l7df9a4*>(object);
    self->vtable = g_unk_7101a72d70 + 2;
    fn_71007d762c(reinterpret_cast<char*>(self) + 0x40);
    self->vtable = g_unk_7101a73188 + 2;
    self->field_0x78 = 0;
    self->field_0x7a = 0;

    u32 a = g_unk_7101647778[0];
    u32 b = g_unk_7101647778[1];
    self->member.field_0x10 = 0;
    self->member.field_0x18 = 0;
    self->member.field_0x20 = 0;
    self->field_0x144 = 0x7fffffff;
    self->times[0][0] = a;
    self->times[0][1] = b;
    self->member.vtable = g_unk_7101a733c8 + 2;
    self->member.field_0x8 = 0;
    self->times[1][0] = a;
    self->times[1][1] = b;
    self->times[2][0] = a;
    self->times[2][1] = b;
    self->times[3][0] = a;
    self->times[3][1] = b;
    self->field_0x148 = 0;

    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    InitHolder(&self->holders[2], 3);
    self->field_0x2a0 = 0;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}

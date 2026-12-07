// CWaterNozzleComponent's unit: its constructor: the component base, the member at +0x40, four value
// holders from +0xf0, a callback list at +0x2b0, then a virtual call on the object. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

extern void* g_unk_7101a7cf10[];
extern void* g_unk_7101a7d0b8[];
extern void* g_unk_7101a7d168[];

struct UnkNozzleDelegate_l8a2864 {
    void* object;
    void (*function)();
};

struct UnkNozzleHolder_l8a2864 {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkNozzleDelegate_l8a2864 field_0x30;
    UnkNozzleDelegate_l8a2864 field_0x40;
    UnkNozzleDelegate_l8a2864 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkNozzleHolder_l8a2864) == 0x70, "holder size");

struct UnkNozzleCallbackList_l8a2864 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u32 capacity;
    bool field_0x1c;
    u32 flags;
    base::IAllocator* allocator;
    u32 count;
    u64 data;
    u16 field_0x48;
    u32 field_0x4c;
};

struct UnkWaterNozzleComponent_l8a2864 {
    void** vtable;
    u8 pad_0x8[0x38];
    void** member_vtable;  // 0x40
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    u8 pad_0x64[0x80];
    u32 field_0xe4;
    u16 field_0xe8;
    u8 pad_0xea[0x6];
    UnkNozzleHolder_l8a2864 holders[4];  // 0xf0
    UnkNozzleCallbackList_l8a2864 list;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkWaterNozzleComponent_l8a2864, holders) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkWaterNozzleComponent_l8a2864, list) == 0x2b0, "layout");

static inline void InitHolder(UnkNozzleHolder_l8a2864* holder, u32 id) {
    holder->owner = nullptr;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 2;
    holder->field_0x2c = 1;
    holder->vtable = g_unk_7101a7d0b8 + 2;
    holder->field_0x30 = {nullptr, nullptr};
    holder->field_0x40 = {nullptr, nullptr};
    holder->field_0x50 = {nullptr, nullptr};
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

void fn_71008a2864(UnkWaterNozzleComponent_l8a2864* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a7cf10 + 2;
    self->member_vtable = g_unk_7101a7d168 + 2;
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    self->field_0xe4 = 5;
    self->field_0xe8 = 0;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    InitHolder(&self->holders[3], 3);
    InitHolder(&self->holders[2], 4);


    self->list.vtable = g_unk_7101a20998 + 2;
    self->list.field_0x8 = 0;
    self->list.field_0x10 = 0;
    self->list.capacity = 10;
    self->list.field_0x1c = true;
    self->list.flags = 15;
    self->list.allocator = GetDefaultAllocator();
    self->list.vtable = g_unk_7101a33fa0 + 2;
    self->list.count = 0;
    self->list.data = 0;
    self->list.field_0x48 = 0;
    self->list.field_0x4c = 0;

    void (*fn)(void*) = reinterpret_cast<void (**)(void*)>(*reinterpret_cast<void***>(self))[3];
    fn(self);
}

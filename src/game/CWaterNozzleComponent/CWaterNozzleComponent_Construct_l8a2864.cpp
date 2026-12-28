// CWaterNozzleComponent's unit: its constructor: the component base, the member at +0x40, four value
// holders from +0xf0, a callback list at +0x2b0, then a virtual call on the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

extern char g_unk_7101a7cf10[];  // the component's vtable
extern void* g_unk_7101a7d0b8[];
extern char g_unk_7101a7d168[];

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
    // The callback list, written out flat.
    void** list_vtable;  // 0x2b0
    void* list_data;
    u64 list_counts;
    u32 list_step;  // 0x2c8
    bool list_grow;
    u32 list_flags;
    base::IAllocator* list_allocator;  // 0x2d8
    u32 field_0x2e0;
    void* field_0x2e8;
    u8 pad_0x2f0[8];
    bool field_0x2f8;
    bool field_0x2f9;
    u32 field_0x2fc;
};
static_assert(__builtin_offsetof(UnkWaterNozzleComponent_l8a2864, holders) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkWaterNozzleComponent_l8a2864, list_vtable) == 0x2b0, "layout");
static_assert(__builtin_offsetof(UnkWaterNozzleComponent_l8a2864, field_0x2fc) == 0x2fc, "layout");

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
    self->vtable = reinterpret_cast<void**>(g_unk_7101a7cf10 + 0x10);
    self->member_vtable = reinterpret_cast<void**>(g_unk_7101a7d168 + 0x10);
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    self->field_0xe4 = 5;
    self->field_0xe8 = 0;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    InitHolder(&self->holders[2], 4);
    InitHolder(&self->holders[3], 3);

    self->list_vtable = g_unk_7101a20998 + 2;
    self->list_data = nullptr;
    self->list_counts = 0;
    self->list_step = 10;
    self->list_grow = true;
    self->list_flags = 0xf;
    self->list_allocator = GetDefaultAllocator();
    self->field_0x2e0 = 0;
    self->list_vtable = g_unk_7101a33fa0 + 2;
    self->field_0x2e8 = nullptr;
    self->field_0x2f8 = false;
    self->field_0x2f9 = false;
    self->field_0x2fc = 0;

    reinterpret_cast<void (*)(void*)>(self->vtable[3])(self);
}

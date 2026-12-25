// CCharClassEmmyValveComponent's unit: constructor of the component; base ctor, three value holders, a sub-object,
// then a virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassEmmyValveComponent.h"
#include "game/CComponent.h"
#include "types.h"

extern void* g_unk_7101a70730[];
void fn_71007b44ac(void* self);

struct UnkEmmyValveDelegate_l7b4a88 {
    void* object;
    void (*function)();
};

struct UnkEmmyValveHolder_l7b4a88 {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkEmmyValveDelegate_l7b4a88 field_0x30;
    UnkEmmyValveDelegate_l7b4a88 field_0x40;
    UnkEmmyValveDelegate_l7b4a88 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkEmmyValveHolder_l7b4a88) == 0x70, "holder size");

struct UnkEmmyValve_l7b4a88 {
    void** vtable;
    u8 pad_0x8[0x38];
    void** field_0x40;
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    u8 pad_0x64[0x80];
    u32 field_0xe4;
    u16 field_0xe8;
    u8 pad_0xea[6];
    UnkEmmyValveHolder_l7b4a88 holders[3];  // 0xf0
    u64 field_0x240;
    u64 field_0x248;
    u64 field_0x250;
    u8 sub_0x258[0x38];
    u8 field_0x290;
};
static_assert(__builtin_offsetof(UnkEmmyValve_l7b4a88, holders) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmmyValve_l7b4a88, sub_0x258) == 0x258, "layout");
static_assert(__builtin_offsetof(UnkEmmyValve_l7b4a88, field_0x290) == 0x290, "layout");

static inline void InitHolder(UnkEmmyValveHolder_l7b4a88* holder, u32 id) {
    holder->owner = nullptr;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 2;
    holder->field_0x2c = 1;
    holder->vtable = g_unk_7101a70730 + 2;
    holder->field_0x30 = {nullptr, nullptr};
    holder->field_0x40 = {nullptr, nullptr};
    holder->field_0x50 = {nullptr, nullptr};
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

void fn_71007b4a88(UnkStateObject* object) {
    fn_71010c4148(object);
    UnkEmmyValve_l7b4a88* self = reinterpret_cast<UnkEmmyValve_l7b4a88*>(object);
    self->vtable = reinterpret_cast<void**>(g_unk_7101a70560 + 0x10);
    self->field_0x40 = reinterpret_cast<void**>(g_unk_7101a707e0 + 0x10);
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    self->field_0xe4 = 4;
    self->field_0xe8 = 0;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    InitHolder(&self->holders[2], 3);
    self->field_0x240 = 0;
    self->field_0x248 = 0;
    self->field_0x250 = 0;
    fn_71007b44ac(self->sub_0x258);
    self->field_0x290 = 0;
    reinterpret_cast<void (*)(void*)>(self->vtable[3])(self);
}

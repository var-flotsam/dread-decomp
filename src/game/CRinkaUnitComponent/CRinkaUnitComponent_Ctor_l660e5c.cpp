// CRinkaUnitComponent's unit: constructor of the component; base ctor, three limits, three value holders and a
// member object, then the class defaults.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CComponent.h"
#include "game/CRinkaUnitComponent.h"
#include "types.h"

struct UnkNode;

extern void* g_unk_7101a5bda8[];

struct UnkRinkaDelegate_l660e5c {
    void* object;
    void (*function)();
};

struct UnkRinkaHolder_l660e5c {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkRinkaDelegate_l660e5c field_0x30;
    UnkRinkaDelegate_l660e5c field_0x40;
    UnkRinkaDelegate_l660e5c field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkRinkaHolder_l660e5c) == 0x70, "holder size");

struct UnkRinkaMember_l660e5c {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
};

struct UnkRinkaRef_l660e5c {
    void* object;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkRinkaUnit_l660e5c {
    void** vtable;
    u8 pad_0x8[0x40];
    s32 limits[3];  // 0x48
    u8 pad_0x54[4];
    UnkRinkaHolder_l660e5c holders[3];  // 0x58
    UnkRinkaMember_l660e5c member;      // 0x1a8
    u8 pad_0x1d0[0x7c];
    u32 field_0x24c;
    u16 field_0x250;
    u8 pad_0x252[6];
    u32 field_0x258;
    UnkRinkaRef_l660e5c ref;  // 0x260
};
static_assert(__builtin_offsetof(UnkRinkaUnit_l660e5c, holders) == 0x58, "layout");
static_assert(__builtin_offsetof(UnkRinkaUnit_l660e5c, member) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkRinkaUnit_l660e5c, field_0x24c) == 0x24c, "layout");
static_assert(__builtin_offsetof(UnkRinkaUnit_l660e5c, ref) == 0x260, "layout");

static inline void InitHolder(UnkRinkaHolder_l660e5c* holder, u32 id) {
    holder->owner = nullptr;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 2;
    holder->field_0x2c = 1;
    holder->vtable = g_unk_7101a5bda8 + 2;
    holder->field_0x30 = {nullptr, nullptr};
    holder->field_0x40 = {nullptr, nullptr};
    holder->field_0x50 = {nullptr, nullptr};
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100660e5c(UnkStateObject* object) {
    fn_71010c4148(object);
    UnkRinkaUnit_l660e5c* self = reinterpret_cast<UnkRinkaUnit_l660e5c*>(object);
    self->vtable = g_unk_7101a5bc30 + 2;
    self->limits[0] = 0x7fffffff;
    self->limits[1] = 0x7fffffff;
    self->limits[2] = 0x7fffffff;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    InitHolder(&self->holders[2], 3);
    self->member.vtable = g_unk_7101a5be58 + 2;
    self->member.field_0x8 = 0;
    self->member.field_0x10 = 0;
    self->member.field_0x18 = 0;
    self->member.field_0x20 = 0;
    self->field_0x24c = 4;
    self->field_0x250 = 0;
    self->field_0x258 = 0;
    self->ref = {nullptr, 0, 0};
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}

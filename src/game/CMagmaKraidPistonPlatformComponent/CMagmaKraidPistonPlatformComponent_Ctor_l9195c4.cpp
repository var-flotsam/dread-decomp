// CMagmaKraidPistonPlatformComponent's unit: the constructor: the component base, a member at +0x40, four
// value holders (1 to 4) and a listener, then the default values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CAbilityGhostAura.h"
#include "game/CComponent.h"
#include "game/CMagmaKraidPistonPlatformComponent.h"
#include "types.h"

extern char g_unk_7101a81d90[];

struct UnkKraidMember_l9195c4 {
    char* vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
};

struct UnkKraidDelegate_l9195c4 {
    void* object;
    void (*function)();
};

struct UnkKraidHolder_l9195c4 {
    char* vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkKraidDelegate_l9195c4 field_0x30;
    UnkKraidDelegate_l9195c4 field_0x40;
    UnkKraidDelegate_l9195c4 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkKraidHolder_l9195c4) == 0x70, "holder size");

struct UnkKraidPistonPlatform_l9195c4 {
    char* vtable;
    u8 pad_0x8[0x38];
    UnkKraidMember_l9195c4 member;  // 0x40
    u8 pad_0x68[0x7c];
    u32 field_0xe4;
    u16 field_0xe8;
    u8 pad_0xea[6];
    UnkKraidHolder_l9195c4 holders[4];  // 0xf0
    u32 field_0x2b0;
    u8 pad_0x2b4[4];
    void** listener_vtable;  // 0x2b8
    u64 field_0x2c0;
    u64 field_0x2c8;
    u64 field_0x2d0;
};
static_assert(__builtin_offsetof(UnkKraidPistonPlatform_l9195c4, holders) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkKraidPistonPlatform_l9195c4, listener_vtable) == 0x2b8, "layout");

static inline void InitHolder(UnkKraidHolder_l9195c4* holder, u32 id) {
    holder->owner = nullptr;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 2;
    holder->field_0x2c = 1;
    holder->vtable = g_unk_7101a81d90 + 0x10;
    holder->field_0x30 = {nullptr, nullptr};
    holder->field_0x40 = {nullptr, nullptr};
    holder->field_0x50 = {nullptr, nullptr};
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71009195c4(UnkKraidPistonPlatform_l9195c4* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a81c18 + 0x10;
    self->member.field_0x20 = 0;
    self->member.field_0x10 = 0;
    self->member.field_0x18 = 0;
    self->member.vtable = g_unk_7101a81e40 + 0x10;
    self->member.field_0x8 = 0;
    self->field_0xe4 = 0x7fffffff;
    self->field_0xe8 = 0;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    InitHolder(&self->holders[2], 3);
    InitHolder(&self->holders[3], 4);
    self->field_0x2b0 = 0;
    self->listener_vtable = g_unk_7101a22d48 + 2;
    self->field_0x2c0 = 0;
    self->field_0x2c8 = 0;
    self->field_0x2d0 = 0;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}

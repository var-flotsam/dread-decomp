// UnkTU2595: constructor of a music trigger: the base constructor, a sub-object at +0x58, three value
// holders numbered 1 to 3, then the name "PROLOGUE".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkTU2595.h"
#include "game/UnkTU2725.h"
#include "types.h"

extern void* g_unk_7101caa790[];

struct UnkPrologueDelegate_lf13318 {
    void* object;
    void (*function)();
};

struct UnkPrologueHolder_lf13318 {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkPrologueDelegate_lf13318 field_0x30;
    UnkPrologueDelegate_lf13318 field_0x40;
    UnkPrologueDelegate_lf13318 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkPrologueHolder_lf13318) == 0x70, "holder size");

struct UnkPrologueTrigger_lf13318 {
    void** vtable;
    u8 name[0x48];  // +0x8: a CRntString
    u8 field_0x50;
    u8 pad_0x51[7];
    void** field_0x58;
    u64 field_0x60;
    u64 field_0x68;
    u64 field_0x70;
    u32 field_0x78;
    u8 pad_0x7c[0x80];
    u32 field_0xfc;
    u16 field_0x100;
    u8 pad_0x102[6];
    UnkPrologueHolder_lf13318 holders[3];  // 0x108
    u32 field_0x258;
};
static_assert(__builtin_offsetof(UnkPrologueTrigger_lf13318, field_0xfc) == 0xfc, "layout");
static_assert(__builtin_offsetof(UnkPrologueTrigger_lf13318, holders) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkPrologueTrigger_lf13318, field_0x258) == 0x258, "layout");

static inline void InitHolder(UnkPrologueHolder_lf13318* holder, u32 id) {
    holder->owner = nullptr;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 2;
    holder->field_0x2c = 1;
    holder->vtable = g_unk_7101caa790 + 2;
    holder->field_0x30 = {nullptr, nullptr};
    holder->field_0x40 = {nullptr, nullptr};
    holder->field_0x50 = {nullptr, nullptr};
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

void fn_7100f13318(UnkMusicTrigger* object) {
    fn_7101186780(object);
    UnkPrologueTrigger_lf13318* self = reinterpret_cast<UnkPrologueTrigger_lf13318*>(object);
    self->vtable = reinterpret_cast<void**>(g_unk_7101caa6d8 + 0x10);
    self->field_0x58 = reinterpret_cast<void**>(g_unk_7101caa840 + 0x10);
    self->field_0x60 = 0;
    self->field_0x68 = 0;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    self->field_0xfc = 0x7fffffff;
    self->field_0x100 = 0;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 2);
    InitHolder(&self->holders[2], 3);
    self->field_0x258 = 0;
    CRntString_AssignCString(reinterpret_cast<base::global::CRntString*>(self->name), "PROLOGUE");
    self->field_0x50 = 0;
}

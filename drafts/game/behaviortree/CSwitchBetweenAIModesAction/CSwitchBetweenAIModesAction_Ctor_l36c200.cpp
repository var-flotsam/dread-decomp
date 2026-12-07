// behaviortree::CSwitchBetweenAIModesAction: the constructor. The action base runs, then the id members start
// as the empty id, the counters and flags get their defaults and the vtable slot 3 finishes the object.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a24aa8[];

struct UnkModeTail_c200 {
    u32 flags;
    u8 pad_0x4[4];
    CStrId current;  // 0x70
    UnkModeTail_c200() : flags(0x1000000), current(CStrId::Empty()) {}
};

struct UnkSwitchModesAction_c200 : UnkBehaviorTreeNodeBase {
    CStrId name;  // 0x30
    CStrId id_0x38;
    CStrId id_0x40;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u8 pad_0x54[4];
    CStrId enter;  // 0x58
    CStrId exit;   // 0x60
    UnkModeTail_c200 tail;  // 0x68
    u16 field_0x78;
    u8 pad_0x7a[6];
    u64 field_0x80;
    u64 field_0x88;
    u64 field_0x90;
    void** link_vtable;  // 0x98
    u64 field_0xa0;
    u64 field_0xa8;
    u64 field_0xb0;
};
static_assert(__builtin_offsetof(UnkSwitchModesAction_c200, name) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkSwitchModesAction_c200, link_vtable) == 0x98, "layout");

void fn_710036c200(UnkSwitchModesAction_c200* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a24aa8 + 2;
    new (&self->name) CStrId(CStrId::Empty());
    new (&self->id_0x38) CStrId(CStrId::Empty());
    new (&self->id_0x40) CStrId(CStrId::Empty());
    self->field_0x48 = 0;
    self->field_0x4c = 0;
    self->field_0x50 = 6;
    new (&self->enter) CStrId(CStrId::Empty());
    new (&self->exit) CStrId(CStrId::Empty());
    new (&self->tail) UnkModeTail_c200();
    self->field_0x78 = 1;
    self->field_0x80 = 0;
    self->field_0x88 = 0;
    self->link_vtable = g_unk_7101a22d48 + 2;
    self->field_0xa0 = 0;
    self->field_0xa8 = 0;
    self->field_0xb0 = 0;
    reinterpret_cast<void (*)(UnkSwitchModesAction_c200*)>(self->vtable[3])(self);
}

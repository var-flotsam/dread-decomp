// behaviortree::CSwitchBetweenAIModesAction: the constructor. The action base runs, the ids start empty, the
// counters and flags get their defaults and vtable slot 3 finishes the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "types.h"

using base::global::CStrId;

struct UnkSwitchModesAction_c200 : UnkBehaviorTreeNodeBase {
    CStrId id_0x30;
    CStrId id_0x38;
    CStrId id_0x40;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u8 pad_0x54[4];
    CStrId id_0x58;
    CStrId id_0x60;
    bool field_0x68;
    bool field_0x69;
    bool field_0x6a;
    bool field_0x6b;
    u8 pad_0x6c[4];
    CStrId id_0x70;
    bool field_0x78;
    bool field_0x79;
    u8 pad_0x7a[6];
    u64 field_0x80;
    u64 field_0x88;
    u64 field_0x90;
    void** link_vtable;  // 0x98
    u64 field_0xa0;
    u64 field_0xa8;
    u64 field_0xb0;
};
static_assert(__builtin_offsetof(UnkSwitchModesAction_c200, id_0x30) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkSwitchModesAction_c200, id_0x70) == 0x70, "layout");
static_assert(__builtin_offsetof(UnkSwitchModesAction_c200, link_vtable) == 0x98, "layout");

void fn_710036c200(UnkSwitchModesAction_c200* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a24aa8 + 2;
    new (&self->id_0x30) CStrId(CStrId::Empty());
    new (&self->id_0x38) CStrId(CStrId::Empty());
    new (&self->id_0x40) CStrId(CStrId::Empty());
    self->field_0x48 = 0;
    self->field_0x4c = 0;
    self->field_0x50 = 6;
    new (&self->id_0x58) CStrId(CStrId::Empty());
    new (&self->id_0x60) CStrId(CStrId::Empty());
    self->field_0x68 = false;
    self->field_0x69 = false;
    self->field_0x6a = false;
    self->field_0x6b = true;
    new (&self->id_0x70) CStrId(CStrId::Empty());
    self->field_0x78 = true;
    self->field_0x79 = false;
    self->field_0x80 = 0;
    self->field_0x88 = 0;
    self->link_vtable = g_unk_7101a22d48 + 2;
    self->field_0xa0 = 0;
    self->field_0xa8 = 0;
    self->field_0xb0 = 0;
    reinterpret_cast<void (*)(UnkSwitchModesAction_c200*)>(self->vtable[3])(self);
}

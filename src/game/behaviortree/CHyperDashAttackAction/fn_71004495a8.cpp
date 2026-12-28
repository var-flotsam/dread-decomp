// Constructor of a node: runs its base constructor, sets the vtable, builds an empty string at
// +0x30, leaves an id as the empty string, clears the remaining fields and gives an embedded
// listener its vtable.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkPacked.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "types.h"

using base::global::StrIdBase;

struct UnkListener_4495a8 {
    void** vtable;
    u64 field_0x8;
};

struct UnkNode_4495a8 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    base::UnkNamedEntry field_0x30;
    StrIdBase field_0x60;
    u16 field_0x68;
    u8 pad_0x6a[10];
    UnkPacked<u64> field_0x74;
    UnkPacked<u64> field_0x7c;
    u8 pad_0x84[4];
    UnkListener_4495a8 field_0x88;
    u64 field_0x98;
    u64 field_0xa0;
    u8 pad_0xa8[8];
    u64 field_0xb0;
    u64 field_0xb8;
    u32 field_0xc0;
};

void fn_71004495a8(UnkNode_4495a8* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a36838[2];
    CRntString_ConstructFromCString(&self->field_0x30, "");
    self->field_0x60.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x60.data = &g_string_pool->empty;
    self->field_0x68 = 1;
    self->field_0x74.v = 0;
    self->field_0x7c.v = 0;
    self->field_0x88.vtable = &g_unk_7101a22d48[2];
    self->field_0x88.field_0x8 = 0;
    self->field_0x98 = 0;
    self->field_0xa0 = 0;
    self->field_0xb0 = 0;
    self->field_0xb8 = 0;
    self->field_0xc0 = 0;
}

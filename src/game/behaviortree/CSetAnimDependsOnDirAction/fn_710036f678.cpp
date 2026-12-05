// Constructor of a node: runs its base constructor, sets the vtable, names seven string ids,
// initialises its flag and number fields, leaves an id as the empty string and builds a string
// with inline storage.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkPacked.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

using base::global::UnkStrId;
using base::global::StrIdBase;

struct UnkInlineStr {
    u8 str[0x30];
    void** vtable;
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;
};

struct UnkNode_36f678 : UnkBehaviorTreeNodeBase {
    UnkStrId field_0x30;
    UnkStrId field_0x38;
    UnkStrId field_0x40;
    UnkStrId field_0x48;
    UnkStrId field_0x50;
    UnkStrId field_0x58;
    UnkStrId field_0x60;
    u64 field_0x68[2];
    u8 pad_0x78[4];
    UnkPacked<u64> field_0x7c;
    u32 field_0x84;
    bool field_0x88;
    u8 pad_0x89;
    bool bCheckInSmartlink;
    u8 pad_0x8b;
    bool bCheckInTurn;
    u8 pad_0x8d[3];
    StrIdBase field_0x90;
    UnkInlineStr field_0x98;
};

void fn_710036f678(UnkNode_36f678* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a24d08[2];
    new (&self->field_0x30) UnkStrId("", true);
    new (&self->field_0x38) UnkStrId("", true);
    new (&self->field_0x40) UnkStrId("", true);
    new (&self->field_0x48) UnkStrId("", true);
    new (&self->field_0x50) UnkStrId("", true);
    new (&self->field_0x58) UnkStrId("", true);
    new (&self->field_0x60) UnkStrId("", true);
    *reinterpret_cast<u16*>(&self->pad_0x78) = 0x100;
    self->field_0x68[0] = 0;
    self->field_0x68[1] = 0;
    self->field_0x7c.v = -1;
    self->field_0x84 = -1;
    self->field_0x88 = false;
    self->bCheckInSmartlink = false;
    self->bCheckInTurn = false;
    self->field_0x90.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x90.data = &g_string_pool->empty;
    CRntString_InitWithAllocator(reinterpret_cast<base::global::CRntString*>(&self->field_0x98),
                  reinterpret_cast<base::IAllocator*>(&self->field_0x98.vtable));
    self->field_0x98.vtable = &g_inline_string_256_allocator_vtable[2];
    self->field_0x98.field_0x138 = 0;
    self->field_0x98.field_0x140 = 0;
}

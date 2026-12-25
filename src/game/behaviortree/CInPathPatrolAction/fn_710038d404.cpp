// Constructor of an object derived from fn_7100393e68's: sets its vtable, clears its members, names
// six string ids with the empty string, sets some flags, gives a second vtable-bearing sub-object
// at +0xa8 and finishes in vtable slot 0x18 of the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CInPathPatrolAction.h"
#include "types.h"

using base::global::CStrId;

typedef u64 u64_a4 __attribute__((aligned(4)));

typedef void** UnkVtable;

struct UnkNode_38d404 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    u64 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
    u64 field_0x48;
    u8 field_0x50;
    u8 pad_0x51[3];
    u32 field_0x54;
    u64 field_0x58;
    u64 field_0x60;
    CStrId field_0x68;
    CStrId field_0x70;
    CStrId field_0x78;
    CStrId field_0x80;
    CStrId field_0x88;
    CStrId field_0x90;
    u16 field_0x98;
    u8 field_0x9a;
    u8 pad_0x9b;
    u64_a4 field_0x9c;
    u16 field_0xa4;
    u8 pad_0xa6[2];
    void** field_0xa8;
    u64 field_0xb0;
    u64 field_0xb8;
    u64 field_0xc0;
    u8 pad_0xc8;
    u8 bAlwaysInDir;

    void vf_0x18() {
        reinterpret_cast<void (*)(UnkNode_38d404*)>(vtable[3])(this);
    }
};

void fn_710038d404(UnkNode_38d404* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a26730 + 2;
    self->field_0x30 = 0;
    self->field_0x38 = 0;
    self->field_0x40 = 0;
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x54 = 0x7fffffff;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    new (&self->field_0x68) CStrId("", true);
    new (&self->field_0x70) CStrId("", true);
    new (&self->field_0x78) CStrId("", true);
    new (&self->field_0x80) CStrId("", true);
    new (&self->field_0x88) CStrId("", true);
    new (&self->field_0x90) CStrId("", true);
    self->field_0x98 = 0;
    self->field_0x9a = 0;
    self->field_0x9c = 0;
    self->field_0xa4 = 0;
    self->field_0xa8 = g_unk_7101a22d48 + 2;
    self->field_0xb0 = 0;
    self->field_0xb8 = 0;
    self->field_0xc0 = 0;
    self->bAlwaysInDir = 0;
    self->vf_0x18();
}

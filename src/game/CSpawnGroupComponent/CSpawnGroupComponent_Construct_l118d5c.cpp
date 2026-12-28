// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): the component's constructor: the component base,
// its lists (the holders' list reserving one slot), two callback sets, flags, timers, the named strings and
// the two string ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CComponent.h"
#include "game/CSpawnGroupComponent.h"
#include "game/UnkCallbackSet_7101a20950.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

void fn_710111f9b4(void* self);

// A holder (0x40 bytes), as include/game/UnkSpawnHolder.h has it, with its move.
struct UnkSpawnHolder_l118d5c {
    virtual ~UnkSpawnHolder_l118d5c();
    u8 data[0x38];

    UnkSpawnHolder_l118d5c(UnkSpawnHolder_l118d5c&& other);  // fn_710111fd80
};

// The holders' list: grows by 3, one slot reserved from the start.
struct UnkSpawnHolderList_l118d5c : CRntVector<UnkSpawnHolder_l118d5c> {
    UnkSpawnHolderList_l118d5c() : CRntVector(5, 3) { Reserve(1); }
};

// The member at +0x3e0, built out of line.
struct alignas(8) UnkSpawnState_l118d5c {
    u8 data[0x38];

    UnkSpawnState_l118d5c() { fn_710111f9b4(this); }
};

struct UnkSpawnName_l118d5c : CRntString {
    UnkSpawnName_l118d5c() : CRntString(g_empty_text) {}
};

struct UnkSpawnGroupComponent_l118d5c {
    void** vtable;
    u8 pad_0x8[0x38];  // the component base
    CRntVector<void*> field_0x40;
    UnkSpawnHolderList_l118d5c holders;  // 0x68
    CRntVector<void*> field_0x90;
    UnkCallbackSet_7101a20950 set_0xb8;
    UnkCallbackSet_7101a20950 set_0xf8;
    u64 field_0x138;
    bool field_0x140;
    UnkSpawnName_l118d5c name;  // 0x148
    f32 field_0x178;
    f32 field_0x17c;
    f32 field_0x180;
    f32 field_0x184;
    f32 field_0x188;
    f32 field_0x18c;
    s32 field_0x190;
    s32 field_0x194;
    s32 field_0x198;
    u8 pad_0x19c[4];
    bool field_0x1a0;
    s32 field_0x1a4;
    void* collider;  // 0x1a8
    bool field_0x1b0;
    bool field_0x1b1;
    bool field_0x1b2;
    bool field_0x1b3;
    bool field_0x1b4;
    bool field_0x1b5;
    bool field_0x1b6;
    bool field_0x1b7;
    bool field_0x1b8;
    bool field_0x1b9;
    CStrId id_0x1c0;
    UnkSpawnName_l118d5c name_0x1c8;
    UnkSpawnName_l118d5c name_0x1f8;
    UnkSpawnName_l118d5c name_0x228;
    UnkSpawnName_l118d5c name_0x258;
    UnkSpawnName_l118d5c name_0x288;
    UnkSpawnName_l118d5c name_0x2b8;
    UnkSpawnName_l118d5c name_0x2e8;
    UnkSpawnName_l118d5c name_0x318;
    UnkSpawnName_l118d5c name_0x348;
    UnkSpawnName_l118d5c name_0x378;
    UnkSpawnName_l118d5c name_0x3a8;
    u32 field_0x3d8;
    UnkSpawnState_l118d5c state;  // 0x3e0
    CStrId id_0x418;
};
static_assert(sizeof(UnkSpawnGroupComponent_l118d5c) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkSpawnGroupComponent_l118d5c, field_0x138) == 0x138, "layout");
static_assert(__builtin_offsetof(UnkSpawnGroupComponent_l118d5c, field_0x1a0) == 0x1a0, "layout");
static_assert(__builtin_offsetof(UnkSpawnGroupComponent_l118d5c, field_0x1b9) == 0x1b9, "layout");
static_assert(__builtin_offsetof(UnkSpawnGroupComponent_l118d5c, name_0x1c8) == 0x1c8, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7101118d5c(UnkSpawnGroupComponent_l118d5c* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101cb2680 + 2;
    new (&self->field_0x40) CRntVector<void*>(0xf);
    new (&self->holders) UnkSpawnHolderList_l118d5c;
    new (&self->field_0x90) CRntVector<void*>(0xf);
    new (&self->set_0xb8) UnkCallbackSet_7101a20950;
    new (&self->set_0xf8) UnkCallbackSet_7101a20950;
    self->field_0x138 = 0;
    self->field_0x140 = false;
    new (&self->name) UnkSpawnName_l118d5c;
    self->field_0x178 = 0.0f;
    self->field_0x17c = 0.0f;
    self->field_0x180 = 0.0f;
    self->field_0x184 = -1.0f;
    self->field_0x188 = 0.0f;
    self->field_0x18c = 0.0f;
    self->field_0x190 = 0;
    self->field_0x194 = 0;
    self->field_0x198 = 0;
    self->field_0x1a0 = false;
    self->field_0x1a4 = 0;
    self->collider = nullptr;
    self->field_0x1b0 = false;
    self->field_0x1b1 = false;
    self->field_0x1b2 = false;
    self->field_0x1b3 = false;
    self->field_0x1b4 = false;
    self->field_0x1b5 = false;
    self->field_0x1b6 = false;
    self->field_0x1b7 = false;
    self->field_0x1b8 = false;
    self->field_0x1b9 = true;
    new (&self->id_0x1c0) CStrId(g_empty_str_id);
    new (&self->name_0x1c8) UnkSpawnName_l118d5c;
    new (&self->name_0x1f8) UnkSpawnName_l118d5c;
    new (&self->name_0x228) UnkSpawnName_l118d5c;
    new (&self->name_0x258) UnkSpawnName_l118d5c;
    new (&self->name_0x288) UnkSpawnName_l118d5c;
    new (&self->name_0x2b8) UnkSpawnName_l118d5c;
    new (&self->name_0x2e8) UnkSpawnName_l118d5c;
    new (&self->name_0x318) UnkSpawnName_l118d5c;
    new (&self->name_0x348) UnkSpawnName_l118d5c;
    new (&self->name_0x378) UnkSpawnName_l118d5c;
    new (&self->name_0x3a8) UnkSpawnName_l118d5c;
    self->field_0x3d8 = 0;
    new (&self->state) UnkSpawnState_l118d5c;
    new (&self->id_0x418) CStrId(g_empty_str_id);
}

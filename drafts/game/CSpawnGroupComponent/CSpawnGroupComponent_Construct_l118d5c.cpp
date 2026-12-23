// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): the component's constructor: the component base,
// its lists (the holders' list reserving one slot), two callback sets, flags, timers, the named strings and
// the two string ids. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CComponent.h"
#include "game/CSpawnGroupComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern void* g_unk_7101cb2680[];  // The component's vtable.
void fn_710111f9b4(void* self);

// A holder (0x40 bytes): moved by fn_710111fd80, destroyed through its vtable's first slot.
struct UnkSpawnHolder_l118d5c {
    void** vtable;
    u8 data[0x38];

    UnkSpawnHolder_l118d5c(UnkSpawnHolder_l118d5c&& other) { fn_710111fd80(this, &other); }
    ~UnkSpawnHolder_l118d5c() { reinterpret_cast<void (*)(UnkSpawnHolder_l118d5c*)>(vtable[0])(this); }
};

// The holders' list: grows by 3, one slot reserved from the start.
struct UnkSpawnHolderList_l118d5c : CRntVector<UnkSpawnHolder_l118d5c> {
    UnkSpawnHolderList_l118d5c() : CRntVector(5, 3) { Reserve(1); }
};

// A callback set (0x40 bytes): the base part, then its own vtable.
struct UnkSpawnCallbackSetBase_l118d5c {
    void** vtable = g_unk_7101a20998 + 2;
    CRntVector<void*> callbacks{0xf};
    u32 field_0x30 = 0;
};

struct UnkSpawnCallbackSet_l118d5c : UnkSpawnCallbackSetBase_l118d5c {
    u64 field_0x38;

    UnkSpawnCallbackSet_l118d5c() {
        vtable = g_unk_7101a20950 + 2;
        field_0x38 = 0;
    }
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
    UnkSpawnCallbackSet_l118d5c set_0xb8;
    UnkSpawnCallbackSet_l118d5c set_0xf8;
    bool field_0x138;
    bool field_0x139;
    bool field_0x13a;
    bool field_0x13b;
    bool field_0x13c;
    bool field_0x13d;
    bool field_0x13e;
    bool field_0x13f;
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
    UnkSpawnName_l118d5c names[11];  // 0x1c8
    u32 field_0x3d8;
    UnkSpawnState_l118d5c state;  // 0x3e0
    CStrId id_0x418;
};
static_assert(sizeof(UnkSpawnGroupComponent_l118d5c) == 0x420, "layout");

void fn_7101118d5c(char* p) {
    auto* self = reinterpret_cast<UnkSpawnGroupComponent_l118d5c*>(p);
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101cb2680 + 2;
    new (&self->field_0x40) CRntVector<void*>(0xf);
    new (&self->holders) UnkSpawnHolderList_l118d5c;
    new (&self->field_0x90) CRntVector<void*>(0xf);
    new (&self->set_0xb8) UnkSpawnCallbackSet_l118d5c;
    new (&self->set_0xf8) UnkSpawnCallbackSet_l118d5c;
    self->field_0x138 = false;
    self->field_0x139 = false;
    self->field_0x13a = false;
    self->field_0x13b = false;
    self->field_0x13c = false;
    self->field_0x13d = false;
    self->field_0x13e = false;
    self->field_0x13f = false;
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
    new (&self->names) UnkSpawnName_l118d5c[11];
    self->field_0x3d8 = 0;
    new (&self->state) UnkSpawnState_l118d5c;
    new (&self->id_0x418) CStrId(g_empty_str_id);
}

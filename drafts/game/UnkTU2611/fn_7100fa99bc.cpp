// UnkTU2611 (tools/tu_map.py unit 2611): the default constructor of a sub-area's 0x188-byte record: empty ids,
// empty lists, the sub-record built and reset, the nine ids set to the empty id and the id list cleared.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkObject_lfa45a4;
void fn_7100fa45a4(UnkObject_lfa45a4* self);
void fn_7100fa64bc(void* self);

struct UnkSubareaStaticZero_lfa99bc {
    u32 value;
    UnkSubareaStaticZero_lfa99bc() : value(0) {}
};

inline const UnkSubareaStaticZero_lfa99bc& UnkSubareaStaticZero() {
    static UnkSubareaStaticZero_lfa99bc s_value asm("g_unk_7172719980");
    return s_value;
}

struct UnkIds_lfa99bc {
    CStrId ids[9];
};

struct UnkSubAreaData_lfa99bc {
    CStrId name;
    u64 field_0x8;
    CRntVector<void*> field_0x10;
    u8 field_0x38[0xd0];
    UnkIds_lfa99bc field_0x108;
    CRntVector<void*> field_0x150;  // CStrId elements
    u32 field_0x178;
    u32 field_0x17c;
    u16 field_0x180;
};
static_assert(__builtin_offsetof(UnkSubAreaData_lfa99bc, field_0x108) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkSubAreaData_lfa99bc, field_0x150) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkSubAreaData_lfa99bc, field_0x178) == 0x178, "layout");

static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_7100fa99bc(UnkGeneratorRecord_ovb0120* self_) {
    UnkSubAreaData_lfa99bc* self = reinterpret_cast<UnkSubAreaData_lfa99bc*>(self_);

    new (&self->name) CStrId(CStrId::Empty());
    self->field_0x8 = 0;
    new (&self->field_0x10) CRntVector<void*>(0xf);
    fn_7100fa45a4(reinterpret_cast<UnkObject_lfa45a4*>(self->field_0x38));
    MakeEmpty(&self->field_0x108.ids[0]);
    MakeEmpty(&self->field_0x108.ids[1]);
    MakeEmpty(&self->field_0x108.ids[2]);
    MakeEmpty(&self->field_0x108.ids[3]);
    MakeEmpty(&self->field_0x108.ids[4]);
    MakeEmpty(&self->field_0x108.ids[5]);
    MakeEmpty(&self->field_0x108.ids[6]);
    MakeEmpty(&self->field_0x108.ids[7]);
    MakeEmpty(&self->field_0x108.ids[8]);
    new (&self->field_0x150) CRntVector<void*>(0xf);
    self->field_0x178 = UnkSubareaStaticZero().value;
    self->field_0x17c = UnkSubareaStaticZero().value;
    self->field_0x180 = 0;
    self->field_0x10.count = 0;

    fn_7100fa64bc(self->field_0x38);
    self->field_0x108.ids[0] = CStrId::Empty();
    self->field_0x108.ids[1] = CStrId::Empty();
    self->field_0x108.ids[2] = CStrId::Empty();
    self->field_0x108.ids[3] = CStrId::Empty();
    self->field_0x108.ids[4] = CStrId::Empty();
    self->field_0x108.ids[5] = CStrId::Empty();
    self->field_0x108.ids[6] = CStrId::Empty();
    self->field_0x108.ids[7] = CStrId::Empty();
    self->field_0x108.ids[8] = CStrId::Empty();
    CStrId* list = reinterpret_cast<CStrId*>(self->field_0x150.data);
    for (u32 i = 0; i < self->field_0x150.count; ++i)
        list[i].Reset();
    self->field_0x150.count = 0;
}

// CCharClassVulkranAIComponent's unit (tools/tu_map.py unit 1083): the constructor of the class whose
// destructor is fn_71006da89c (src/game/CCharClassVulkranAIComponent/CCharClassVulkranAIComponent_Dtor_A4_b70.cpp):
// the base constructor fn_7100416db8, the vtable 0x7101a687e8, four records (a small array, a string
// id set to base::global::CStrId::Empty(), two floats of -1) at +0x570, an array of records at +0x690 and a string
// id at +0x6d8 set to the empty string.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "game/CCharClassVulkranAIComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkObject_7100416db8;

struct UnkVulkranRecord_ovb0142 {
    base::global::CRntVector<u32> values{15};
    CStrId id = base::global::CStrId::Empty();
    f32 field_0x30 = -1.0f;
    f32 field_0x34 = -1.0f;
    u64 field_0x38 = 0;
    u64 field_0x40 = 0;
};

struct UnkCharClassVulkran_ovb0142 {
    void** vtable;
    u8 pad_0x8[0x568];
    UnkVulkranRecord_ovb0142 records[4];  // 0x570
    base::global::CRntVector<UnkVulkranRecord_ovb0142> list{15};  // 0x690
    u8 pad_0x6b8[0x20];
    base::global::StringPoolEntry* id;  // 0x6d8
};
static_assert(__builtin_offsetof(UnkCharClassVulkran_ovb0142, id) == 0x6d8, "layout");

void fn_71006da644(UnkCharClassVulkran_ovb0142* self) {
    fn_7100416db8(reinterpret_cast<UnkObject_7100416db8*>(self));
    self->vtable = g_unk_7101a687e8 + 2;
    new (&self->records[0]) UnkVulkranRecord_ovb0142;
    new (&self->records[1]) UnkVulkranRecord_ovb0142;
    new (&self->records[2]) UnkVulkranRecord_ovb0142;
    new (&self->records[3]) UnkVulkranRecord_ovb0142;
    new (&self->list) base::global::CRntVector<UnkVulkranRecord_ovb0142>(15);
    self->id = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id = &g_string_pool->empty;
}

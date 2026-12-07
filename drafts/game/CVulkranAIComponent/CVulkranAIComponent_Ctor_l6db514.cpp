// CVulkranAIComponent unit: the constructor. Runs the behaviour-tree base, sets the vtable, then
// clears the fields, three arrays and an empty string id. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a688d0[];

struct UnkVulkranAI_l6db514 {
    void** vtable;
    u8 pad_0x8[0x146c0];
    u64 field_0x146c8;
    u8 pad_0x146d0[0xc];
    f32 field_0x146dc;
    f32 field_0x146e0;
    u8 field_0x146e4;
    u8 pad_0x146e5[3];
    base::global::CRntVector<void*> list_0x146e8;
    CStrId id_0x14710;
    f32 field_0x14718;
    f32 field_0x1471c;
    u64 field_0x14720;
    u64 field_0x14728;
    u8 field_0x14730;
    u8 pad_0x14731[2];
    u8 field_0x14733;
    u8 pad_0x14734[4];
    base::global::CRntVector<void*> list_0x14738;
    base::global::CRntVector<void*> list_0x14760;
};

void fn_71006db514(UnkVulkranAI_l6db514* self) {
    fn_710036932c(reinterpret_cast<UnkComponent_71004076e4*>(self));
    self->vtable = g_unk_7101a688d0 + 2;
    self->field_0x146c8 = 0;
    self->field_0x146e4 = 0;
    self->field_0x146dc = -1.0f;
    self->field_0x146e0 = 0.0f;
    new (&self->list_0x146e8) base::global::CRntVector<void*>(0xf);
    new (&self->id_0x14710) CStrId(base::global::CStrId::Empty());
    self->field_0x14718 = -1.0f;
    self->field_0x1471c = -1.0f;
    self->field_0x14728 = 0;
    self->field_0x14730 = 0;
    self->field_0x14720 = 0;
    self->field_0x14733 = 1;
    new (&self->list_0x14738) base::global::CRntVector<void*>(0xf);
    new (&self->list_0x14760) base::global::CRntVector<void*>(0xf);
}

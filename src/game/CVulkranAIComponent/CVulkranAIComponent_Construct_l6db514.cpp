// CVulkranAIComponent unit: the constructor. Runs the behaviour-tree base, sets the vtable, then
// clears the fields, three arrays and an empty string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a688d0[];

// What the AI aims at: its name, two times (none yet) and what goes with them.
struct UnkVulkranTarget_l6db514 {
    CStrId name;
    f32 field_0x8;
    f32 field_0xc;
    u64 field_0x10;
    u64 field_0x18;
    bool field_0x20;
    u8 pad_0x21[2];
    bool field_0x23;

    UnkVulkranTarget_l6db514()
        : name(CStrId::Empty()), field_0x8(-1.0f), field_0xc(-1.0f), field_0x10(0), field_0x18(0), field_0x20(false) {}
};

struct UnkVulkranAI_l6db514 {
    void** vtable;
    u8 pad_0x8[0x146c0];
    u64 field_0x146c8;
    u8 pad_0x146d0[0xc];
    f32 field_0x146dc;
    f32 field_0x146e0;
    bool field_0x146e4;
    u8 pad_0x146e5[3];
    base::global::CRntVector<void*> list_0x146e8;
    UnkVulkranTarget_l6db514 target;  // 0x14710
    base::global::CRntVector<void*> list_0x14738;
    base::global::CRntVector<void*> list_0x14760;
};

void fn_71006db514(UnkVulkranAI_l6db514* self) {
    fn_710036932c(reinterpret_cast<UnkComponent_71004076e4*>(self));
    self->vtable = g_unk_7101a688d0 + 2;
    self->field_0x146c8 = 0;
    self->field_0x146dc = -1.0f;
    self->field_0x146e0 = 0.0f;
    self->field_0x146e4 = false;
    new (&self->list_0x146e8) base::global::CRntVector<void*>(0xf);
    new (&self->target) UnkVulkranTarget_l6db514();
    self->target.field_0x23 = true;
    new (&self->list_0x14738) base::global::CRntVector<void*>(0xf);
    new (&self->list_0x14760) base::global::CRntVector<void*>(0xf);
}

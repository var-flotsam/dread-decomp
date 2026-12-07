// CQuetzoaAIComponent's unit: the component's constructor without the final virtual call. Runs the
// base constructor and two member constructors, builds two callback sets and clears its fields.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

extern void* g_unk_7101a5a240[];
extern void* g_unk_7101a22d48[];

char* fn_7100643e98(char* p0);
char* fn_7100645370(char* p0);

struct UnkCallbackBase_l649b44 {
    void** vtable;
    base::global::CRntVector<void*> field_0x8;
    u32 field_0x30;
    UnkCallbackBase_l649b44() : vtable(&g_unk_7101a20998[2]), field_0x8(0xf), field_0x30(0) {}
};

struct UnkCallbackElem_l649b44 : UnkCallbackBase_l649b44 {
    void* field_0x38;
    u32 field_0x40;
    UnkCallbackElem_l649b44() {
        vtable = &g_unk_7101a20950[2];
        field_0x38 = nullptr;
        field_0x40 = 0;
    }
};

struct UnkListener_l649b44 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
};

struct UnkQuetzoaAI_l649b44 {
    void** vtable;
    u8 pad_0x8[0x14998];
    char field_0x149a0[0x40];
    char field_0x149e0[0x40];
    u64 field_0x14a20;
    u64 field_0x14a28;
    UnkCallbackElem_l649b44 field_0x14a30;
    UnkCallbackElem_l649b44 field_0x14a78;
    u64 field_0x14ac0[4];
    u64 field_0x14ae0;
    u8 field_0x14ae8;
    u8 pad_0x14ae9[0xb];
    u32 field_0x14af4;
    u32 field_0x14af8;
    u32 field_0x14afc;
    UnkListener_l649b44 field_0x14b00;
};

void fn_7100649b44(UnkQuetzoaAI_l649b44* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a5a240 + 2;
    fn_7100643e98(self->field_0x149a0);
    fn_7100645370(self->field_0x149e0);
    self->field_0x14a20 = 0;
    self->field_0x14a28 = 0;
    new (&self->field_0x14a30) UnkCallbackElem_l649b44();
    new (&self->field_0x14a78) UnkCallbackElem_l649b44();
    self->field_0x14ac0[0] = 0;
    self->field_0x14ac0[1] = 0;
    self->field_0x14ac0[2] = 0;
    self->field_0x14ac0[3] = 0;
    self->field_0x14ae0 = 0;
    self->field_0x14ae8 = 0;
    self->field_0x14af4 = 0;
    self->field_0x14af8 = 0;
    self->field_0x14afc = 0;
    self->field_0x14b00.vtable = g_unk_7101a22d48 + 2;
    self->field_0x14b00.field_0x8 = 0;
    self->field_0x14b00.field_0x10 = 0;
    self->field_0x14b00.field_0x18 = 0;
}

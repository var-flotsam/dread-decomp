// Constructor of a component: runs the base and two member constructors, then sets its defaults (ids
// of -1.0, an empty array of step 10 with flags 0xf, a copy of the default string id) and finishes
// by calling the vtable's slot at +0x18 on itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBigkranXAIComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkComponent_3f543c {
    void** vtable;
    u8 pad_0x8[0x149b0];
    u64 field_0x149b8;
    u8 field_0x149c0[0x60];
    u8 field_0x14a20[0x128];
    u8 field_0x14b48;
    u8 pad_0x14b49[3];
    f32 field_0x14b4c;
    f32 field_0x14b50;
    u8 pad_0x14b54[4];
    base::global::CRntVector<void*> field_0x14b58;
    CStrId field_0x14b80;
    f32 field_0x14b88;
    f32 field_0x14b8c;
    u64 field_0x14b90;
    u64 field_0x14b98;
    u16 field_0x14ba0;
};

void fn_71003e5994(UnkComponent_3f543c* self);
void fn_71003ea504(void* member);
void CBigkranXSpitAttack_Construct(void* member);

void fn_71003f543c(UnkComponent_3f543c* self) {
    fn_71003e5994(self);
    self->vtable = g_unk_7101a31448 + 2;
    self->field_0x149b8 = 0;
    fn_71003ea504(self->field_0x149c0);
    CBigkranXSpitAttack_Construct(self->field_0x14a20);
    self->field_0x14b48 = 0;
    self->field_0x14b4c = -1.0f;
    self->field_0x14b50 = 0.0f;
    new (&self->field_0x14b58) base::global::CRntVector<void*>(0xf);
    new (&self->field_0x14b80) CStrId(base::global::CStrId::Empty());
    self->field_0x14b88 = -1.0f;
    self->field_0x14b8c = -1.0f;
    self->field_0x14b90 = 0;
    self->field_0x14b98 = 0;
    self->field_0x14ba0 = 0;
    reinterpret_cast<void (*)(UnkComponent_3f543c*)>(self->vtable[3])(self);
}

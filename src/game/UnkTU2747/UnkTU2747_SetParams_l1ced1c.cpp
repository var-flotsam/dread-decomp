// GUI::CDisplayObject unit: writes a set of floats into the parameter block the display object hands out,
// marks it dirty when the second float turns positive, and tells the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "types.h"

struct UnkGuiParamBlock_sp {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(f32 value);
    bool dirty;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
};

struct UnkGuiParams_gdo;

void fn_71011ced1c(UnkGuiDisplayObject* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, bool flag) {
    UnkGuiParamBlock_sp* first = reinterpret_cast<UnkGuiParamBlock_sp*>(fn_71011ce0d8(self));
    first->field_0xc = c;
    first->field_0x10 = d;
    first->field_0x14 = e;
    first->field_0x18 = f;
    first->field_0x20 = a;
    UnkGuiParamBlock_sp* second = reinterpret_cast<UnkGuiParamBlock_sp*>(fn_71011ce0d8(self));
    f32 old = second->field_0x1c;
    second->field_0x1c = b;
    if (b > 0.0f && old <= 0.0f)
        second->dirty = true;
    self->vf_0xa0();
    if (flag)
        first->vf_0x18(0.0f);
    self->vf_0xa0();
}

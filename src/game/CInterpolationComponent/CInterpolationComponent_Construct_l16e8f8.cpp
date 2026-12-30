// CInterpolationComponent's constructor (refl_Construct): the component base, the members' first values, then the
// class's default values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/math/CVector.h"
#include "game/CComponent.h"
#include "types.h"

using base::math::CVector3D;

extern void* g_unk_7101cb4388[];

// The members of CInterpolationComponent (reflected/CInterpolationComponent.h), whose own initialisers run in another
// order than the original's stores.
struct UnkInterpolationComponent_l16e8f8 {
    void** vtable;
    u8 pad_0x8[0x38];
    CVector3D field_0x40;
    CVector3D field_0x4c;
    f32 field_0x58;
    f32 field_0x5c;
    u32 field_0x60;
    u32 field_0x64;
    f32 field_0x68;
    u32 field_0x6c;
    u32 field_0x70;
    f32 field_0x74;
    f32 field_0x78;
    CVector3D field_0x7c;
    f32 field_0x88;
    f32 field_0x8c;
    bool field_0x90;
};
static_assert(__builtin_offsetof(UnkInterpolationComponent_l16e8f8, field_0x90) == 0x90, "layout");

void fn_710116e8f8(void* object) {
    fn_71010c4148(static_cast<UnkStateObject*>(object));
    UnkInterpolationComponent_l16e8f8* self = static_cast<UnkInterpolationComponent_l16e8f8*>(object);
    self->vtable = g_unk_7101cb4388 + 2;
    self->field_0x40 = CVector3D{};
    self->field_0x4c = CVector3D{};
    self->field_0x58 = 0.0f;
    self->field_0x5c = 0.0f;
    self->field_0x7c = CVector3D{};
    self->field_0x68 = 1.0f;
    self->field_0x70 = 1;
    self->field_0x74 = 1.0f;
    self->field_0x60 = 1;
    self->field_0x64 = 1;
    self->field_0x6c = 1;
    self->field_0x78 = -1.0f;
    self->field_0x88 = 0.0f;
    self->field_0x8c = 0.0f;
    self->field_0x90 = false;
    CBaseObject_ApplyDefaultValues(static_cast<UnkNode*>(object));
}

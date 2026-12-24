// Unit 1442 of tools/tu_map.py: sets the vector at +0xf4 to the one at +0xfc turned a quarter turn, on the side of the
// vector that slot 0x370 of the object at +0x38 gives. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU1440.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkEmmyMovement_A3_b66;
void fn_7100571660(UnkEmmyMovement_A3_b66* self);

struct UnkInner_b334 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkObject_b334 {
    void** vtable;
    u8 pad_0x8[0x120];
    UnkInner_b334* field_0x128;
    u8 pad_0x130[0xc];
    CVector3D field_0x13c;
    u8 pad_0x148[0xc];
    UnkVec3 field_0x154;

    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkObject_b334*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkAI_b334 {
    u8 pad_0x0[0x70];
    u32 count;  // 0x70
    u8 pad_0x74[0x20];
    u8 field_0x94;
};

struct UnkOwner_b334 {
    u8 pad_0x0[0x240];
    UnkAI_b334* ai;  // 0x240
};

struct UnkUnit1442Start {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkOwner_b334* owner;  // 0x30
    UnkObject_b334* field_0x38;
    u8 pad_0x40[0x49];
    bool field_0x89;
    u8 pad_0x8a[2];
    CVector2D field_0x8c;
    u8 pad_0x94[0x14];
    u8 field_0xa8;
    u8 pad_0xa9[0x4b];
    CVector2D field_0xf4;
    CVector2D field_0xfc;
    u8 pad_0x104[0x39];
    u8 field_0x13d;

    void SetVector(const UnkVec3& v) { fn_710007b444(&field_0xfc, &v); }

    void vf_0xa0() { reinterpret_cast<void (*)(UnkUnit1442Start*)>(vtable[0xa0 / 8])(this); }
};

void fn_710096b334(UnkUnit1442Start* self) {
    fn_7100969130(reinterpret_cast<char*>(self));
    UnkObject_b334* object = self->field_0x38;
    self->field_0xa8 = 0;
    self->field_0x13d = 1;
    if (object->field_0x128 && object->field_0x128->field_0x10) {
        CVector2D out;
        fn_710007b430(&out, &object->field_0x13c);
        self->field_0x8c.x = out.x;
        self->field_0x8c.y = out.y;
        self->SetVector(object->field_0x154);
        object = self->field_0x38;
    }
    if (object) {
        if (fn_710009d50c(reinterpret_cast<base::reflection::ReflectedObject*>(object)->refl_GetDynamicClass(), fn_710057134c()))
            fn_7100571660(reinterpret_cast<UnkEmmyMovement_A3_b66*>(object));
    }
    base::math::Vector3 given = self->field_0x38->vf_0x370();
    f32 y = -self->field_0xfc.x;
    self->field_0xf4.x = self->field_0xfc.y;
    self->field_0xf4.y = y;

    CVector2D dir;
    fn_710007b430(&dir, reinterpret_cast<const CVector3D*>(&given));
    f32 dot = self->field_0xf4.x * dir.x + self->field_0xf4.y * dir.y;
    if (dot < -0.001f || (dot < 0.001f && dot > -0.001f && !self->field_0x89)) {
        self->field_0xf4.x = -self->field_0xf4.x;
        self->field_0xf4.y = -self->field_0xf4.y;
    }
    UnkVec2Result copy(self->field_0xf4.x, self->field_0xf4.y);
    self->field_0xf4.x = copy.x;
    self->field_0xf4.y = copy.y;
    if (UnkAI_b334* ai = self->owner->ai) {
        u32 count = ai->count;
        bool open = ai->field_0x94 == 0;
        if (count != ((count != 0) & open))
            self->vf_0xa0();
    }
}

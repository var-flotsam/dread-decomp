// CDropterDiveAttack: whether a point ahead of the actor, or one to its side, is free in the actor's
// collision shape. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "types.h"

char* fn_7101127ac4(char* p0);

struct UnkDiveShape {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool vf_0x50(const base::math::CVector2D* point);
};

struct UnkDiveLink {
    u8 pad_0x0[0x10];
    char* field_0x10;
};

struct UnkDiveActor {
    u8 pad_0x0[0x38];
    u8 field_0x38[0xc];  // the transform
    f32 field_0x44;      // translation x
    u8 pad_0x48[0xc];
    f32 field_0x54;      // translation y
    u8 pad_0x58[0xc];
    f32 field_0x64;      // translation z
    u8 pad_0x68[0x190];
    void* field_0x1f8;   // the movement
    u8 pad_0x200[0x198];
    UnkDiveLink* field_0x398;
};
static_assert(__builtin_offsetof(UnkDiveActor, field_0x1f8) == 0x1f8, "UnkDiveActor layout");
static_assert(__builtin_offsetof(UnkDiveActor, field_0x398) == 0x398, "UnkDiveActor layout");

struct UnkDiveAttack {
    u8 pad_0x0[8];
    UnkDiveActor* actor;
};

static inline const base::math::Matrix44& Transform(UnkDiveActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

bool fn_71004ea7b0(UnkDiveAttack* self) {
    f32 reach = fn_7100977b20(self->actor->field_0x1f8);
    UnkDiveActor* actor = self->actor;
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    const base::math::Matrix44& m = Transform(actor);
    reach += 100.0f;
    f32 aheadX = x + reach * m.m[2];
    f32 aheadY = y + reach * m.m[6];
    f32 aheadZ = z + reach * m.m[10];
    base::math::CVector3D target = {aheadX, aheadY, aheadZ};

    UnkDiveLink* link = self->actor->field_0x398;
    if (link != nullptr && link->field_0x10 != nullptr) {
        UnkDiveShape* shape = reinterpret_cast<UnkDiveShape*>(fn_7101127ac4(link->field_0x10));
        if (shape != nullptr) {
            base::math::CVector2D point;
            fn_710007b430(&point, &target);
            if (!shape->vf_0x50(&point))
                return true;

            // The unit x axis, or its negation when the actor faces the other way.
            bool facingRight = Transform(self->actor).m[2] > 0.0f;
            f32 dirX = facingRight ? 1.0f : -1.0f;
            f32 dirYZ = facingRight ? 0.0f : -0.0f;
            actor = self->actor;
            f32 sideX = actor->field_0x44 + reach * dirX;
            f32 sideY = actor->field_0x54 + reach * dirYZ;
            f32 sideZ = actor->field_0x64 + reach * dirYZ;
            target = {sideX, sideY, sideZ};
            fn_710007b430(&point, &target);
            if (!shape->vf_0x50(&point))
                return true;
        }
    }
    return false;
}

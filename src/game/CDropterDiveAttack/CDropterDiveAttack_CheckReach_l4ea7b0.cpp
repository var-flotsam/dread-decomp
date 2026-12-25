// CDropterDiveAttack's unit (tools/tu_map.py unit 778): whether the shape of the owner's area leaves out a point
// ahead of the owner, or one beside it along the world's x axis on the side it faces, both 100 past the
// movement's reach.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkTU2704.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkDropterShape_l4ea7b0 {
    void** vtable;

    bool Contains(const CVector2D* point) {
        return reinterpret_cast<bool (*)(UnkDropterShape_l4ea7b0*, const CVector2D*)>(vtable[0x50 / 8])(this, point);
    }
};

struct UnkDropterArea_l4ea7b0 {
    u8 pad_0x0[0x10];
    char* field_0x10;
};

struct UnkDropterActor_l4ea7b0 : UnkActor {
    u8 pad_0x380[0x18];
    UnkDropterArea_l4ea7b0* area;  // 0x398
};

static inline const Matrix44& Transform(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const Matrix44*>(actor->field_0x38));
}

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline CVector3D Forward(UnkActor* actor) {
    const Matrix44& m = Transform(actor);
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

inline CVector3D operator*(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

static inline bool IsInside(UnkDropterShape_l4ea7b0* shape, CVector2D& point, const CVector3D& target) {
    fn_710007b430(&point, &target);
    return shape->Contains(&point);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71004ea7b0(UnkDropterDive_ovb0132* self) {
    f32 reach = fn_7100977b20(self->owner->field_0x1f8);
    CVector3D position = Position(self->owner);
    CVector3D forward = Forward(self->owner);
    reach += 100.0f;
    CVector3D target = position + reach * forward;
    CVector2D point;

    UnkDropterArea_l4ea7b0* area = static_cast<UnkDropterActor_l4ea7b0*>(self->owner)->area;
    if (area && area->field_0x10) {
        auto* shape = reinterpret_cast<UnkDropterShape_l4ea7b0*>(fn_7101127ac4(area->field_0x10));
        if (shape) {
            if (!IsInside(shape, point, target))
                return true;
            const CVector3D right = {1.0f, 0.0f, 0.0f};
            const Matrix44& m = Transform(self->owner);
            target = Position(self->owner) + reach * (m.m[2] > 0.0f ? right : -right);
            if (!IsInside(shape, point, target))
                return true;
        }
    }
    return false;
}

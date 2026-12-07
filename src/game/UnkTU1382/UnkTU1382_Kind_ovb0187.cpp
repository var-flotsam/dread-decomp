// Unit 1382: a vector picked by kind. Names and layouts are placeholders.
#include "base/math/UnkZeroVector3.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::CVector3D fn_71008e6254(const base::math::CVector3D* v, s32 kind) {
    if (u32(kind - 3) >= 2) {
        if (kind == 5 || kind == 2)
            return *reinterpret_cast<const base::math::CVector3D*>(&g_unk_710164779c);
        return *v;
    }
    return base::math::CVector3D(v->x, v->y, 0.0f);
}

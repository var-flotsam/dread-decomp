// Dispatches a query against a collision shape by the shape's type, forwarding to the
// type-specific query; one type is handled inline with the query box moved into the shape's space.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkLocalQuery.h"
#include "game/UnkQueryBox.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

struct UnkShape_7100d56604 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
};

struct UnkShape1;
struct UnkShape2;
struct UnkShape4;
struct UnkShape8;
struct UnkShape40;
struct UnkShape10_d56604 {
    char pad[0xa8];
    char field_0xa8[8];
};

template <class T, u32 Type>
static inline T* ShapeCast(UnkShape_7100d56604* s) {
    return s->GetType() == Type ? reinterpret_cast<T*>(s) : nullptr;
}

struct UnkWorld;
UnkFlags_d56604 fn_7100d56cec(UnkWorld* self, const UnkQueryBox* box, UnkShape1* shape, const UnkMtx34* xf, void* arg);
UnkFlags_d56604 fn_7100d56930(UnkWorld* self, const UnkQueryBox* box, UnkShape2* shape, const UnkMtx34* xf, void* arg, u32 arg2);
UnkFlags_d56604 fn_7100d56b08(UnkWorld* self, const UnkQueryBox* box, UnkShape4* shape, const UnkMtx34* xf, void* arg, u32 arg2);
UnkFlags_d56604 fn_7100d56ec8(UnkWorld* self, const UnkQueryBox* box, UnkShape8* shape, const UnkMtx34* xf, void* arg, u32 arg2);
UnkFlags_d56604 fn_7100d570cc(UnkWorld* self, const UnkQueryBox* box, UnkShape40* shape, const UnkMtx34* xf, void* arg, u32 arg2);

// fn_7100d65b70 with this file's result and shape types.
using UnkQueryShape10_d56604 = UnkFlags_d56604 (*)(UnkShape10_d56604* shape, const UnkQueryBox* box,
                                                   UnkLocalQuery* query);

// NON_MATCHING(minor): in the inline type-0x10 case the local box translation, the query object's
// field stores and the vtable load are scheduled in a different order; same instructions otherwise.
UnkFlags_d56604 fn_7100d56604(UnkWorld* self, const UnkQueryBox* box, UnkShape_7100d56604* shape, const UnkMtx34* xf, void* arg, u32 arg2) {
    switch (shape->GetType()) {
    case 1:
        return fn_7100d56cec(self, box, ShapeCast<UnkShape1, 1>(shape), xf, arg);
    case 2:
        return fn_7100d56930(self, box, ShapeCast<UnkShape2, 2>(shape), xf, arg, arg2);
    case 4:
        return fn_7100d56b08(self, box, ShapeCast<UnkShape4, 4>(shape), xf, arg, arg2);
    case 8:
        return fn_7100d56ec8(self, box, ShapeCast<UnkShape8, 8>(shape), xf, arg, arg2);
    case 0x40:
        return fn_7100d570cc(self, box, ShapeCast<UnkShape40, 0x40>(shape), xf, arg, arg2);
    case 0x10: {
        UnkShape10_d56604* s = ShapeCast<UnkShape10_d56604, 0x10>(shape);
        UnkFlags_d56604 result = NoFlags_d56604();
        UnkQueryBox local = *box;
        Vec3_d56604 t = xf->GetTranslation();
        local.minX -= t.x;
        local.minY -= t.y;
        local.maxX -= t.x;
        local.maxY -= t.y;
        base::math::CVector3D offset;
        offset.x = t.x;
        offset.y = t.y;
        offset.z = t.z;
        UnkLocalQuery q(offset, s->field_0xa8, arg);
        result = reinterpret_cast<UnkQueryShape10_d56604>(&fn_7100d65b70)(s, &local, &q);
        return UnkFlags_d56604(result);
    }
    }
    return NoFlags_d56604();
}

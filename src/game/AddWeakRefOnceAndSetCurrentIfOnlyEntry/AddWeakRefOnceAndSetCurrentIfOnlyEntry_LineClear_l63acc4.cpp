// AddWeakRefOnceAndSetCurrentIfOnlyEntry's unit (tools/tu_map.py unit 958): whether the straight line from the
// actor's target to a point is clear of the actor's collision shape.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityMultiLockon.h"
#include "game/UnkActor.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkLineArea_l63acc4 {
    u8 pad_0x0[0x10];
    char* field_0x10;
};

struct UnkLineActor_l63acc4 : UnkActor {
    u8 pad_0x380[0x18];
    UnkLineArea_l63acc4* area;  // 0x398
};

struct UnkHitVec_l63acc4 {
    f32 x, y, z;
    UnkHitVec_l63acc4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l63acc4 {
    s32 id;
    UnkHitVec_l63acc4 point;
    UnkHitVec_l63acc4 field_0x10;
    UnkHitVec_l63acc4 normal;
    u32 field_0x28;
    u32 flags;

    UnkCollisionHit_l63acc4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};

// The query's result: the nearest hit from the origin, when one is found.
struct UnkSegmentHitQuery_l63acc4 {
    void** vtable;
    UnkCollisionHit_l63acc4 hit;
    bool found;  // 0x38
    u32 field_0x3c;
    Vector3 origin;  // 0x40
    u64 field_0x50;

    explicit UnkSegmentHitQuery_l63acc4(Vector3 from) {
        vtable = g_unk_7101a23080 + 2;
        found = false;
        origin = from;
        field_0x50 = 0;
    }
};
static_assert(__builtin_offsetof(UnkSegmentHitQuery_l63acc4, origin) == 0x40, "layout");

struct UnkHitSegment_l63acc4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l63acc4(const CVector2D& s, const Vector3& e) {
        start = s;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

static inline UnkShapeTester_A5_b68* Tester_l63acc4() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline Matrix44 Identity_l63acc4() {
    Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

// The query takes the transform as fn_7100d56604 declares it.
static inline const UnkMtx34* AsMtx34_l63acc4(const Matrix44& m) {
    return reinterpret_cast<const UnkMtx34*>(&m);
}

bool fn_710063acc4(UnkNoArg, UnkActor* actor, Vector3 pos) {
    if (actor && fn_7100d7c990(actor)) {
        UnkLineArea_l63acc4* area = static_cast<UnkLineActor_l63acc4*>(actor)->area;
        if (area && area->field_0x10) {
            if (char* shape = fn_7101127ac4(area->field_0x10)) {
                const UnkActor* target = fn_7100d7c990(actor);
                const CVector2D from = {target->field_0x44, target->field_0x54};
                UnkHitSegment_l63acc4 line(from, pos);
                UnkSegmentHitQuery_l63acc4 query(pos);
                fn_7100d56604(reinterpret_cast<UnkWorld*>(Tester_l63acc4()), reinterpret_cast<const UnkQueryBox*>(&line),
                              reinterpret_cast<UnkShape_7100d56604*>(shape), AsMtx34_l63acc4(Identity_l63acc4()), &query,
                              2);
                if (query.found)
                    return false;
            }
        }
    }
    return true;
}

// CRedenkiSwarmControllerComponent's unit (977): builds a list of up to `remaining` points along a direction:
// each step's centre, then points alternating to both sides of it, 55 units apart, as long as the collision
// tree and the owner's area leave them free.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkGameManager.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::Vector3;

extern void* g_unk_7101a5b258[];

// A probe from one point to 50 units beside another, on the side `across` points to.
struct UnkProbe_l6533f0 {
    CVector2D from;
    CVector2D to;
    CVector2D dir;
    UnkProbe_l6533f0(const Vector3& a, const Vector3& b, const CVector2D& across)
        : from{a.x, a.y}, to{b.x - across.x * 50.0f, b.y + across.y * 50.0f}, dir{to.x - from.x, to.y - from.y} {}
};

// What the probe hit (vtable g_unk_7101a5b258).
struct UnkProbeHit_l6533f0 {
    void** vtable;
    s32 field_0x8;
    f32 field_0xc[11];
    bool hit;  // 0x38
    UnkProbeHit_l6533f0() : field_0x8(-1), field_0xc{} {
        vtable = g_unk_7101a5b258 + 2;
        hit = false;
    }
};

struct UnkSwarmArea_l6533f0 {
    UnkShape* Shape() {
        void** vtable = *reinterpret_cast<void***>(this);
        return reinterpret_cast<UnkShape* (*)(UnkSwarmArea_l6533f0*)>(vtable[0x1b8 / 8])(this);
    }
};

// The shape of the swarm's area.
struct UnkAreaShape_l6533f0 {
    UnkShape* shape;
    explicit UnkAreaShape_l6533f0(UnkSwarmArea_l6533f0* area) : shape(area->Shape()) {}
};

static inline UnkShapeTester_A5_b68* Tester_l6533f0() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

static inline base::math::Matrix44 Identity_l6533f0() {
    base::math::Matrix44 identity = {};
    identity.m[15] = 1.0f;
    identity.m[10] = 1.0f;
    identity.m[5] = 1.0f;
    identity.m[0] = 1.0f;
    return identity;
}

static inline UnkFlags_d56604 Cast_l6533f0(UnkShapeTester_A5_b68* tester, const UnkProbe_l6533f0& probe,
                                           UnkShape* shape, const base::math::Matrix44& xf,
                                           UnkProbeHit_l6533f0* hit) {
    return fn_7100d56604(reinterpret_cast<UnkWorld*>(tester), reinterpret_cast<const UnkQueryBox*>(&probe),
                         reinterpret_cast<UnkShape_7100d56604*>(shape), reinterpret_cast<const UnkMtx34*>(&xf), hit,
                         2);
}

// CRntVector's append, growing to the next multiple of the step when full.
static inline void Append_l6533f0(CRntVector<Vector3>& points, const Vector3& value) {
    u32 n = points.count;
    u32 capacity = points.capacity;
    if (capacity <= n && points.step != 0)
        capacity = points.GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    points.Reserve(capacity);
    n = points.count;
    new (&points.data[n]) Vector3(value);
    points.count = n + 1;
}

CRntVector<Vector3> fn_71006533f0(UnkSwarmArea_l6533f0* self, u32 remaining, const Vector3* start,
                                  const Vector3* dir, f32 stepLength, u32 steps, u32* centreIndex) {
    CRntVector<Vector3> points(0xf);
    UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
    UnkTree* tree = world ? static_cast<UnkTree*>(world->field_0x820) : nullptr;

    const CVector2D along{dir->x, dir->y};
    const Vector3 side = Vector3(-along.y, along.x, 0.0f) * 55.0f;
    Vector3 centre = *start;
    u32 width = 1;
    for (u32 i = 0; remaining != 0 && i < steps; ++i, width += 2) {
        *centreIndex = points.count;
        Append_l6533f0(points, centre);
        --remaining;

        Vector3 pos = centre;
        bool turned = false;
        s32 sign = 1;
        for (u32 j = 1, limit = width; remaining != 0 && j < limit;) {
            const Vector3 step = side * (f32)sign;
            const Vector3 offset = turned ? step : step * (f32)j;
            pos = pos + offset;
            const UnkProbe_l6533f0 probe(centre, pos, CVector2D{along.y * (f32)sign, along.x * (f32)sign});
            if (!fn_7100d5c518(tree, 3, reinterpret_cast<const UnkBox*>(&probe), nullptr, 2)) {
                const UnkAreaShape_l6533f0 area(self);
                UnkProbeHit_l6533f0 hit;
                Cast_l6533f0(Tester_l6533f0(), probe, area.shape, Identity_l6533f0(), &hit);
                if (!hit.hit) {
                    Append_l6533f0(points, pos);
                    ++j;
                    if (!turned)
                        sign = -sign;
                    --remaining;
                    continue;
                }
            }
            // Blocked: turn back halfway and try the other side, once.
            if (turned)
                break;
            limit = (limit + j) / 2;
            sign = -sign;
            pos = pos - offset;
            turned = true;
        }

        centre.z += dir->z * stepLength;
        centre.y += dir->y * stepLength;
        centre.x += dir->x * stepLength;
    }
    return points;
}

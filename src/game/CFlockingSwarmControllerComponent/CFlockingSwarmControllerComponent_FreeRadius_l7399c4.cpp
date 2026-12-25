// CFlockingSwarmControllerComponent unit: how far the swarm may spread around a point: sixteen rays of
// twice its radius are cast against its collision shape; the nearest hit inside the radius limits it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityMultiLockon.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The sixteen directions the rays are cast in.
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_710164a968[16];

namespace {

struct UnkHitVec_l7399c4 {
    f32 x, y, z;
    UnkHitVec_l7399c4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l7399c4 {
    s32 id;
    UnkHitVec_l7399c4 point;
    UnkHitVec_l7399c4 field_0x10;
    UnkHitVec_l7399c4 normal;
    u32 field_0x28;
    u32 flags;

    UnkCollisionHit_l7399c4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};

struct UnkSegmentHitQuery_l7399c4 {
    void** vtable;
    UnkCollisionHit_l7399c4 hit;
    bool found;
    u32 field_0x3c;
    CVector3D origin;
    u64 field_0x50;

    explicit UnkSegmentHitQuery_l7399c4(const CVector2D& from) {
        vtable = g_unk_7101a23080 + 2;
        found = false;
        origin.x = from.x;
        origin.y = from.y;
        origin.z = 0.0f;
        field_0x50 = 0;
    }
};

struct UnkHitSegment_l7399c4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l7399c4(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

}  // namespace

struct UnkFlockingSwarm_fsc {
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
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual UnkShape_7100d56604* vf_0x1b8();  // the collision shape
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208();
    virtual void vf_0x210();
    virtual void vf_0x218();
    virtual void vf_0x220();
    virtual void vf_0x228();
    virtual void vf_0x230();
    virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();
    virtual void vf_0x250();
    virtual void vf_0x258();
    virtual void vf_0x260();
    virtual void vf_0x268();
    virtual void vf_0x270();
    virtual void vf_0x278();
    virtual void vf_0x280();
    virtual void vf_0x288();
    virtual void vf_0x290();
    virtual void vf_0x298();
    virtual void vf_0x2a0();
    virtual void vf_0x2a8();
    virtual void vf_0x2b0();
    virtual void vf_0x2b8();
    virtual void vf_0x2c0();
    virtual void vf_0x2c8();
    virtual void vf_0x2d0();
    virtual f32 vf_0x2d8();  // the radius
};

static inline UnkShapeTester_A5_b68* Tester_l7399c4() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline base::math::Matrix44 Identity_l7399c4() {
    base::math::Matrix44 m;
    __builtin_memset(&m, 0, sizeof(m));
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

// The query takes the transform as fn_7100d56604 declares it.
static inline const UnkMtx34* AsMtx34_l7399c4(const base::math::Matrix44& m) {
    return reinterpret_cast<const UnkMtx34*>(&m);
}

// CLEANUP(steering): fixed-store: the identity matrix zeroed whole and then its diagonal stored (Identity_l7399c4)
f32 fn_71007399c4(UnkFlockingSwarm_fsc* self, const CVector2D* pos) {
    f32 radius = self->vf_0x2d8();
    const f32 length = radius + radius;
    UnkShape_7100d56604* shape = self->vf_0x1b8();
    s32 nearest = -1;
    f32 distances[16];
    for (s32 i = 0; i < 16; ++i) {
        const CVector2D& dir = g_unk_710164a968[i];
        CVector2D end;
        end.x = length * dir.x + pos->x;
        end.y = length * dir.y + pos->y;
        UnkHitSegment_l7399c4 ray(*pos, end);
        UnkSegmentHitQuery_l7399c4 query(*pos);
        UnkFlags_d56604 result =
            fn_7100d56604(reinterpret_cast<UnkWorld*>(Tester_l7399c4()), reinterpret_cast<const UnkQueryBox*>(&ray),
                          shape, AsMtx34_l7399c4(Identity_l7399c4()), &query, 2);
        if (!(result.bits & 1))
            continue;
        CVector2D at;
        fn_710007b430(&at, reinterpret_cast<const CVector3D*>(&query.hit.point));
        const f32 dx = pos->x - at.x;
        const f32 dy = pos->y - at.y;
        distances[i] = sqrtf(dx * dx + dy * dy);
        if (nearest < 0 || distances[i] < distances[nearest])
            nearest = i;
    }
    if (nearest >= 0 && distances[nearest] < radius)
        radius = distances[nearest];
    return radius;
}

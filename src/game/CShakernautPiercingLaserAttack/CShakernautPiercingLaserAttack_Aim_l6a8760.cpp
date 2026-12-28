// CShakernautPiercingLaserAttack: aims the laser from the owner's laser node (or its own position),
// casts a 4000-unit segment along the aim and stores where it hits and the beam's length.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

extern const u64 g_unk_710164a660;  // the laser node's id

namespace {

// A counted reference, released when the query goes away.
struct UnkLaserRef {
    base::RefCounted* ptr;

    UnkLaserRef() : ptr(nullptr) {}
    ~UnkLaserRef() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkLaserVec {
    f32 x, y, z;

    UnkLaserVec(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// The closest hit found by the query.
struct UnkLaserHit {
    UnkLaserRef object;
    UnkLaserRef field_0x8;
    s32 id;
    UnkLaserVec point;
    UnkLaserVec field_0x20;
    UnkLaserVec normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkLaserHit()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkLaserHit) == 0x48, "UnkLaserHit layout");

// The segment query's callback object.
struct UnkLaserQuery {
    void** vtable;
    UnkLaserHit hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkLaserQuery(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkLaserQuery() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment tested: its two ends and the vector between them.
struct UnkLaserSegment {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkLaserSegment(const CVector3D& from, const CVector3D& to) {
        start.x = from.x;
        start.y = from.y;
        end.x = to.x;
        end.y = to.y;
        delta.x = to.x - from.x;
        delta.y = to.y - from.y;
    }
};

// The translation and the x axis of a row-major transform.
inline CVector3D Translation(const Matrix44& m) {
    CVector3D v = {m.m[3], m.m[7], m.m[11]};
    return v;
}
inline CVector3D XAxis(const Matrix44& m) {
    CVector3D v = {m.m[0], m.m[4], m.m[8]};
    return v;
}

}  // namespace

struct UnkLaserOwner {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1b0];
    void* field_0x228;  // what shape queries run against
};
static_assert(__builtin_offsetof(UnkLaserOwner, field_0x228) == 0x228, "UnkLaserOwner layout");

struct UnkLaserAttack {
    u8 pad_0x0[0x8];
    UnkLaserOwner* owner;  // 0x8
    u8 pad_0x10[0x64];
    CVector3D origin;     // 0x74
    CVector3D hit;        // 0x80
    CVector3D direction;  // 0x8c
    f32 length;           // 0x98
};
static_assert(__builtin_offsetof(UnkLaserAttack, length) == 0x98, "UnkLaserAttack layout");

void fn_71006a8760(UnkLaserAttack* self) {
    UnkLaserOwner* owner = self->owner;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    CVector3D start3d = Translation(owner->transform);
    self->origin.x = start3d.x;
    self->origin.y = start3d.y;
    self->origin.z = start3d.z;

    Matrix44 node;
    for (int i = 0; i < 16; i++)
        node.m[i] = 0.0f;
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(reinterpret_cast<UnkEntity*>(owner->field_0x228), &g_unk_710164a660, &node, 0)) {
        self->origin = Translation(node);
        self->direction = XAxis(node);
    }

    UnkLaserSegment segment(self->origin, self->direction * 4000.0f + self->origin);
    UnkLaserQuery query(self->origin);
    if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        self->hit.x = query.hit.point.x;
        self->hit.y = query.hit.point.y;
        self->hit.z = query.hit.point.z;
    }

    CVector2D hit2d;
    fn_710007b430(&hit2d, &self->hit);
    CVector2D origin2d;
    fn_710007b430(&origin2d, &self->origin);
    f32 dx = hit2d.x - origin2d.x;
    f32 dy = hit2d.y - origin2d.y;
    self->length = sqrtf(dx * dx + dy * dy) + 100.0f;
}

// CDropterDiveAttack's unit (tools/tu_map.py unit 778): whether the dive has a clear way to the target. A circle
// placed just ahead of the owner and swept back must hit nothing, and one swept from the owner to 50 units past
// the target's "Chest001" collider must hit the target's own body.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkVec3fR;
void RoundVector3ComponentsHalfAwayFromZero(UnkVec3fR* v);

__attribute__((visibility("hidden"))) extern const u8 g_unk_7101649ca4[];

// The groups a collider is in, kept in place.
struct UnkColliderGroups_l4e8f84 {
    u32 count;
    u8 storage[8];  // the first of them

    void* const* begin() const { return reinterpret_cast<void* const*>(storage); }
    void* const* end() const { return begin() + count; }
    bool Contains(void* group) const {
        if (count != 0) {
            if (std::find(begin(), end(), group) != end())
                return true;
        }
        return false;
    }
};

struct UnkCollider_l4e8f84 {
    u8 pad_0x0[0x164];
    UnkColliderGroups_l4e8f84 groups;  // 0x164
};

struct UnkHitObject_l4e8f84 : base::RefCounted {
    UnkCollider_l4e8f84* collider;  // 0x10
};

template <typename T>
struct UnkHitRef_l4e8f84 {
    T* ptr;

    UnkHitRef_l4e8f84() : ptr(nullptr) {}
    ~UnkHitRef_l4e8f84() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l4e8f84 {
    f32 x, y, z;
    UnkHitVec_l4e8f84(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l4e8f84 {
    UnkHitRef_l4e8f84<UnkHitObject_l4e8f84> object;
    UnkHitRef_l4e8f84<base::RefCounted> field_0x8;
    s32 id;
    UnkHitVec_l4e8f84 point;
    UnkHitVec_l4e8f84 field_0x20;
    UnkHitVec_l4e8f84 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l4e8f84()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The nearest hit of a sweep that starts at `origin`.
struct UnkSweepQuery_l4e8f84 {
    void** vtable;
    UnkCollisionHit_l4e8f84 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSweepQuery_l4e8f84(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSweepQuery_l4e8f84() { vtable = g_unk_7101a20ed8 + 2; }
};

// The translation of a transform.
static inline Vector3 Translation(const Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }

static inline Vector3 Position(const UnkActor* actor) {
    return Translation(*reinterpret_cast<const Matrix44*>(actor->field_0x38));
}

// The collision object's transform.
static inline const Matrix44& Transform(UnkCollisionObject* object) {
    return (*reinterpret_cast<const Matrix44& (***)(UnkCollisionObject*)>(object))[0x70 / 8](object);
}

// `v` scaled, the scale first.
inline CVector3D Scaled_l4e8f84(f32 scale, const CVector3D& v) {
    return CVector3D{scale * v.x, scale * v.y, scale * v.z};
}

// Makes `xf` the identity moved to `at`.
inline void PlaceAt_l4e8f84(Matrix44& xf, const CVector3D& at) {
    for (int i = 0; i < 16; i++)
        xf.m[i] = 0.0f;
    xf.m[15] = 1.0f;
    xf.m[10] = 1.0f;
    xf.m[5] = 1.0f;
    xf.m[0] = 1.0f;
    xf.m[3] = at.x;
    xf.m[7] = at.y;
    xf.m[11] = at.z;
}

static inline const CVector3D* Point(const Vector3& v) { return reinterpret_cast<const CVector3D*>(&v); }

// Whether the circle placed by `xf` and moved by `delta` hits anything the dive minds.
static inline bool Sweep(UnkTree* tree, UnkLavaDropsShape_A2_b71& circle, const Matrix44& xf, const CVector2D& delta,
                         UnkSweepQuery_l4e8f84& query) {
    return SweepShapeAgainstCollisionTree(tree, 0x80429, reinterpret_cast<UnkShape*>(&circle),
                                          reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta),
                                          &query, false);
}

// NON_MATCHING(minor): two instructions of the sweeps' set-up in another order, one product in another float register.
bool fn_71004e8f84(UnkDropterDive_ovb0132* self) {
    if (UnkActor* target = fn_7100d7c990(self->owner)) {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        CStrId name("Chest001", true);
        UnkCollisionObject* chest = fn_71008640a4(target->field_0x2a0, &name);
        Vector3 aim;
        if (target->field_0x210 || fn_71009e12d0(target->field_0x208))
            aim = Position(target);
        else
            aim = Translation(Transform(chest));
        RoundVector3ComponentsHalfAwayFromZero(reinterpret_cast<UnkVec3fR*>(&aim));

        Vector3 from;
        from = Position(self->owner);
        Vector3 offset = aim;
        offset.x -= from.x;
        offset.y -= from.y;
        offset.z -= from.z;
        f32 distance = Length(*Point(offset));
        CVector3D dir = Normalized(CVector3D{offset.x, offset.y, 0.0f});

        void* body = fn_71010d7a6c(target->field_0x200);
        if (body) {
            distance += 50.0f;
            CVector3D ahead = Scaled_l4e8f84(12.0f, dir) + *Point(from);
            CVector2D start;
            fn_710007b430(&start, Point(from));
            CVector2D back;
            {
                CVector3D point = ahead - dir * 130.0f;
                fn_710007b430(&back, &point);
            }
            CVector2D past;
            {
                CVector3D point = Scaled_l4e8f84(distance, dir) + *Point(from);
                fn_710007b430(&past, &point);
            }
            CVector2D back_sweep = back - start;
            CVector2D sweep = past - start;

            UnkLavaDropsShape_A2_b71 circle(g_unk_7101649ca4, 40.0f);
            Matrix44 at_owner;
            PlaceAt_l4e8f84(at_owner, *Point(from));
            Matrix44 at_ahead;
            PlaceAt_l4e8f84(at_ahead, ahead);

            UnkSweepQuery_l4e8f84 blocked(CVector3D{start.x, start.y, 0.0f});
            if (!Sweep(tree, circle, at_ahead, back_sweep, blocked)) {
                bool reached;
                {
                    UnkSweepQuery_l4e8f84 query(CVector3D{start.x, start.y, 0.0f});
                    reached = Sweep(tree, circle, at_owner, sweep, query) &&
                              query.hit.object.ptr->collider->groups.Contains(body);
                }
                if (reached)
                    return true;
            }
        }
    }
    return false;
}

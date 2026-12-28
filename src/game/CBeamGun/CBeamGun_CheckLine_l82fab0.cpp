// CBeamGun (unit 1298): checks the line from a point back along a direction by the gun's check distance; when
// asked, a hit in the collision tree on the plane shortens the line to that hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkActor;
struct UnkGun_b44a2;
struct UnkLineCheck_l82fab0;

void fn_71008350e0(UnkGun_b44a2* self, UnkActor* actor, f32* distance, bool* found);
bool fn_7100ecd1a4(UnkLineCheck_l82fab0* self, const Vector3* from, const Vector3* to);
extern UnkGun_b44a2 g_tunable_gun;

struct UnkBeamGun_l82fab0 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
};

struct UnkHitObject_l82fab0 : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l82fab0 {
    UnkHitObject_l82fab0* ptr;

    UnkHitRef_l82fab0() : ptr(nullptr) {}
    ~UnkHitRef_l82fab0() {
        if (UnkHitObject_l82fab0* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A collision hit (0x48 bytes): the object hit, a second reference, an id, the point, two vectors, the
// fraction of the segment travelled and flags.
struct UnkHit_l82fab0 {
    UnkHitRef_l82fab0 object;
    UnkHitRef_l82fab0 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkHit_l82fab0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l82fab0) == 0x48, "UnkHit_l82fab0 layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l82fab0 {
    void** vtable;
    UnkHit_l82fab0 hit;
    bool field_0x50;
    u32 field_0x54;
    Vector3 origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l82fab0(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l82fab0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l82fab0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l82fab0(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta = e - s;
    }
};

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

// Whether `check` accepts the line that ends at `pos`; `dir` is the way the beam points.
bool fn_710082fab0(UnkBeamGun_l82fab0* self, const Vector3* pos, const Vector3* dir, UnkLineCheck_l82fab0* check,
                   bool use_tree) {
    f32 distance = 0.0f;
    bool found = false;
    fn_71008350e0(&g_tunable_gun, self->actor, &distance, &found);
    Vector3 back = *pos - distance * *dir;
    Vector3 start = *pos;
    if (found) {
        if (UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820)) {
            CVector2D start_2d;
            fn_710007b430(&start_2d, reinterpret_cast<const CVector3D*>(&start));
            CVector2D back_2d;
            fn_710007b430(&back_2d, reinterpret_cast<const CVector3D*>(&back));
            UnkSegment_l82fab0 segment(start_2d, back_2d);
            UnkSegmentQuery_l82fab0 query(Vector3(start_2d.x, start_2d.y, 0.0f));
            if (use_tree && fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                Vector3 hit = query.hit.point - *dir;
                if (fn_7100ecd1a4(check, &hit, &start))
                    return true;
            } else {
                if (fn_7100ecd1a4(check, &back, &start))
                    return true;
            }
        }
    } else {
        if (fn_7100ecd1a4(check, &back, &start))
            return true;
    }
    return false;
}

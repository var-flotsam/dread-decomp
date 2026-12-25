// CSamusAirMovementState::CParams' unit (1455): while Samus rises, probes upward from the collider's centre
// and from its two sides; when only one side is blocked, pushes the move sideways away from it, by less near
// a polygon's corner, and marks the push done.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// The movement settings (g_tunable_samus_movement), as far as this function reads them.
struct UnkAirSettings_l98d034 {
    u8 pad_0x0[0x4c];
    f32 probe_margin;  // 0x4c
    f32 push_free;     // 0x50
    f32 push_corner;   // 0x54
    f32 corner_range;  // 0x58
};

// A collision shape: vf_0x18 gives its kind (8 a capsule, 0x10 polygons), vf_0x68 its centre.
struct UnkAirShape_l98d034 {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 polygons[0x10];  // 0xa8

    s32 Kind() { return reinterpret_cast<s32 (*)(UnkAirShape_l98d034*)>(vtable[0x18 / 8])(this); }
    const UnkPolygonCollection2D* Polygons() const {
        return reinterpret_cast<const UnkPolygonCollection2D*>(polygons);
    }
    Vector3 Center() { return reinterpret_cast<Vector3 (*)(UnkAirShape_l98d034*)>(vtable[0x68 / 8])(this); }
};

struct UnkAirCollider_l98d034 {
    u8 pad_0x0[0x158];
    UnkAirShape_l98d034* shape;  // 0x158
};

// What a hit object belongs to.
struct UnkAirHitObject_l98d034 : base::RefCounted {
    UnkAirCollider_l98d034* owner;  // 0x10
};

// A reference to a counted object, released when the count drops to zero.
struct UnkAirHitRef_l98d034 {
    UnkAirHitObject_l98d034* ptr;

    UnkAirHitRef_l98d034() : ptr(nullptr) {}
    ~UnkAirHitRef_l98d034() {
        if (UnkAirHitObject_l98d034* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkAirHitVec_l98d034 {
    f32 x, y, z;

    UnkAirHitVec_l98d034(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A point projected onto the plane.
struct UnkAirPoint2D_l98d034 : CVector2D {
    explicit UnkAirPoint2D_l98d034(const UnkAirHitVec_l98d034& v) {
        fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v));
    }
};

// A collision hit (0x48 bytes).
struct UnkAirHit_l98d034 {
    UnkAirHitRef_l98d034 object;
    UnkAirHitRef_l98d034 field_0x8;
    s32 id;
    UnkAirHitVec_l98d034 point;
    UnkAirHitVec_l98d034 field_0x20;
    UnkAirHitVec_l98d034 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkAirHit_l98d034()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkAirHit_l98d034) == 0x48, "UnkAirHit_l98d034 layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkAirSegmentQuery_l98d034 {
    void** vtable;
    UnkAirHit_l98d034 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkAirSegmentQuery_l98d034(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkAirSegmentQuery_l98d034() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkAirSegment_l98d034 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkAirSegment_l98d034() {}
    UnkAirSegment_l98d034(const CVector3D& s, const CVector3D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
};

struct UnkAirMovement_l98d034 {
    void** vtable;
    u8 pad_0x8[0x3b0];
    UnkAirCollider_l98d034* collider;      // 0x3b8
    UnkAirCollider_l98d034* collider_alt;  // 0x3c0
    u8 pad_0x3c8[4];
    u32 mask;  // 0x3cc

    bool vf_0x350() { return reinterpret_cast<bool (*)(UnkAirMovement_l98d034*)>(vtable[0x350 / 8])(this); }
    UnkAirCollider_l98d034* Collider() const { return collider_alt ? collider_alt : collider; }
};
static_assert(__builtin_offsetof(UnkAirMovement_l98d034, mask) == 0x3cc, "layout");

struct UnkAirOwner_l98d034 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkAirState_l98d034 {
    u8 pad_0x0[0x30];
    UnkAirOwner_l98d034* owner;        // 0x30
    UnkAirMovement_l98d034* movement;  // 0x38
    u8 pad_0x40[0x210 - 0x40];
    bool pushed;  // 0x210
};

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline f32 Square(f32 v) {
    return v * v;
}

inline CVector3D Add_l98d034(const Vector3& a, const Vector3& b) {
    return CVector3D{a.x + b.x, a.y + b.y, a.z + b.z};
}

// Whether the point is close, along x, to the nearer end of the edge.
inline bool NearCorner_l98d034(const UnkSegment2D& edge, const CVector2D& point, const UnkAirSettings_l98d034& settings) {
    f32 to_start = Square(edge.start.x - point.x) + Square(edge.start.y - point.y);
    f32 to_end = Square(edge.end.x - point.x) + Square(edge.end.y - point.y);
    f32 corner = to_start > to_end ? edge.end.x : edge.start.x;
    return fabsf(corner - point.x) < settings.corner_range;
}

inline bool Probe_l98d034(UnkTree* tree, const UnkAirState_l98d034* self, const UnkAirSegment_l98d034& segment,
                          UnkAirSegmentQuery_l98d034& query) {
    return fn_7100d5c518(tree, self->movement->mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}

Vector3 fn_710098d034(UnkAirState_l98d034* self, const Vector3* move) {
    const UnkAirSettings_l98d034* settings = reinterpret_cast<const UnkAirSettings_l98d034*>(&g_tunable_samus_movement);
    if (settings->probe_margin <= 0.0f)
        return *move;
    if (!self->movement->vf_0x350() || move->y <= 0.0f || self->pushed)
        return *move;
    UnkAirShape_l98d034* shape = self->movement->Collider()->shape;
    s32 kind = shape->Kind();
    if (!shape || kind != 8)
        return *move;

    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    CVector3D up = CVector3D{0.0f, 1.0f, 0.0f} * (fn_7100d60238(shape) * 2.0f + settings->probe_margin);
    f32 width = fn_7100d60230(shape) * 0.999f;
    CVector3D center = Add_l98d034(self->owner->transform.GetTranslation(), shape->Center());

    UnkAirSegment_l98d034 center_segment(center, center + up);
    UnkAirSegmentQuery_l98d034 center_query(center);
    bool center_hit = Probe_l98d034(tree, self, center_segment, center_query);

    CVector3D left = center + CVector3D{-1.0f, 0.0f, 0.0f} * width;
    UnkAirSegment_l98d034 left_segment;
    left_segment = UnkAirSegment_l98d034(left, left + up);
    UnkAirSegmentQuery_l98d034 left_query(left);
    bool left_hit = Probe_l98d034(tree, self, left_segment, left_query);

    CVector3D right = center + CVector3D{1.0f, 0.0f, 0.0f} * width;
    UnkAirSegment_l98d034 right_segment(right, right + up);
    UnkAirSegmentQuery_l98d034 right_query(right);
    bool right_hit = Probe_l98d034(tree, self, right_segment, right_query);

    Vector3 push(0.0f, 0.0f, 0.0f);
    if (left_hit || right_hit) {
        f32 limit;
        if (center_hit && left_hit != right_hit) {
            // The smaller push needs the hit close, along x, to the nearer end of the polygon edge it is on.
            limit = settings->push_corner;
            const UnkAirHit_l98d034& hit = center_query.hit;
            UnkAirShape_l98d034* hit_shape = hit.object.ptr->owner->shape;
            if (!hit_shape || hit_shape->Kind() != 0x10 ||
                !NearCorner_l98d034(fn_710012436c(hit_shape->Polygons(), hit.id), UnkAirPoint2D_l98d034(hit.point),
                                    *settings))
                limit = 0.0f;
        } else {
            limit = settings->push_free;
        }

        f32 direction;
        if (left_hit && !right_hit)
            direction = 1.0f;
        else if (!left_hit && right_hit)
            direction = -1.0f;
        else
            direction = 0.0f;

        if (Sign(direction) == Sign(move->x)) {
            f32 room = limit - fabsf(move->x);
            limit = room <= 0.0f ? 0.0f : (room >= limit ? limit : room);
        }
        push.x = direction * limit;
        self->pushed = true;
    }
    return Vector3(push.x + move->x, push.y + move->y, push.z + move->z);
}

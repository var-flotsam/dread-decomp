// build-flags: debug-info
// Unit 1449: moves the body sideways around what is at the aim's position: queries the collision tree with
// the body's shape there, averages up to two hits, and steps to the side of the line to the target that the
// hits are not on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

extern void* g_unk_7101a85cd8[];

// The target: a position source whose slot 0x188 gives its position.
struct UnkTarget_l97d3f8;
struct UnkTargetVtbl_l97d3f8 {
    void* pad_0x0[0x31];
    Vector3 (*GetPosition)(const UnkTarget_l97d3f8* self);  // 0x188
};
struct UnkTarget_l97d3f8 {
    const UnkTargetVtbl_l97d3f8* vtbl;

    Vector3 Position() const { return vtbl->GetPosition(this); }
};

struct UnkMatrix44_7100078c9c {
    f32 m[16];
};

// The grapple movement tunable (g_tunable_samus_grapple_movement_state).
struct UnkGrappleTunable_l97d3f8 {
    u8 pad_0x0[0x48];
    f32 field_0x48;
};

static inline const UnkGrappleTunable_l97d3f8& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l97d3f8&>(g_tunable_samus_grapple_movement_state);
}

// The body moved: its position and collision mask.
struct UnkBody_l97d3f8 {
    u8 pad_0x0[0x1d8];
    CVector3D pos;  // 0x1d8
    u8 pad_0x1e4[0x3cc - 0x1e4];
    u32 mask;  // 0x3cc
};

struct UnkCollider_l97d3f8 {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkOwner_l97d3f8 {
    u8 pad_0x0[0x38];
    UnkBody_l97d3f8* body;  // 0x38
};

struct UnkLink_l97d3f8 {
    u8 pad_0x0[8];
    UnkOwner_l97d3f8* owner;  // 0x8
};

struct UnkSelf_l97d3f8 {
    u8 pad_0x0[8];
    UnkLink_l97d3f8* link;  // 0x8
};

// A scale and two transforms: only their translations are read.
struct UnkAim_l97d3f8 {
    f32 scale;  // 0x0
    base::math::Matrix44 from;
    u8 pad_0x44[0x74];
    base::math::Matrix44 at;  // 0xb8
};
static_assert(__builtin_offsetof(UnkAim_l97d3f8, from) == 0x4, "layout");
static_assert(__builtin_offsetof(UnkAim_l97d3f8, at) == 0xb8, "layout");

static inline void ReleaseRef_l97d3f8(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

#pragma pack(push, 4)
struct UnkHitRecord_l97d3f8 {
    UnkRefObject* first;
    UnkRefObject* second;
    u8 pad_0x10[4];
    CVector3D point;  // 0x14
    u8 pad_0x20[0x28];
};

// The hits of one query (vtable g_unk_7101a85cd8), up to 4.
struct UnkHitList_l97d3f8 {
    void** vtable;
    u32 count;
    u8 storage[4 * sizeof(UnkHitRecord_l97d3f8)];  // 0xc

    UnkHitList_l97d3f8() : vtable(g_unk_7101a85cd8 + 2), count(0) {}

    UnkHitRecord_l97d3f8* begin() { return reinterpret_cast<UnkHitRecord_l97d3f8*>(storage); }
    UnkHitRecord_l97d3f8* end() { return begin() + count; }

    ~UnkHitList_l97d3f8() {
        vtable = g_unk_7101a85cd8 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l97d3f8(begin()[i].second);
            ReleaseRef_l97d3f8(begin()[i].first);
        }
        count = 0;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkHitRecord_l97d3f8) == 0x48, "record");

// A 2D vector copied word by word, as base::math::Vector3 is.
struct UnkVector2_l97d3f8 {
    f32 x, y;

    UnkVector2_l97d3f8(const CVector2D& o) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&o)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&o)[1];
    }
    CVector3D To3D() const { return CVector3D{x, y, 0.0f}; }
};

inline CVector3D operator*(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

inline CVector3D operator/(const CVector3D& v, f32 s) {
    return CVector3D{v.x / s, v.y / s, v.z / s};
}

static inline CVector3D ToCVector3D(const Vector3& v) { return CVector3D{v.x, v.y, v.z}; }

inline CVector3D operator-(const CVector3D& a, const Vector3& b) {
    return CVector3D{a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline Vector3 Translation(const base::math::Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }

static inline CVector3D Sub(const Vector3& a, const Vector3& b) {
    CVector3D r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
static inline bool Query(UnkTree* tree, u32 mask, UnkShape* shape, const UnkMatrix44_7100078c9c& xf,
                         UnkHitList_l97d3f8* hits) {
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                                         hits, 1);
}

static inline CVector3D Scaled_l97d3f8(CVector3D v, f32 s) {
    CVector3D r = {v.x * s, v.y * s, v.z * s};
    return r;
}

static inline void MoveTo(UnkBody_l97d3f8* body, const CVector3D& pos) {
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(body),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&pos), true);
}

void fn_710097d3f8(UnkSelf_l97d3f8* self, const UnkAim_l97d3f8* aim) {
    UnkTarget_l97d3f8* target =
        reinterpret_cast<UnkTarget_l97d3f8*>(fn_710097f1e0(reinterpret_cast<UnkUnit1452_b56*>(self)));
    CVector2D to_target;
    {
        CVector3D offset = Sub(target->Position(), Translation(aim->from));
        fn_710007b430(&to_target, &offset);
    }
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkBody_l97d3f8* body = self->link->owner->body;
    UnkCollider_l97d3f8* collider =
        reinterpret_cast<UnkCollider_l97d3f8*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(body)));
    Vector3 at = Translation(aim->at);
    UnkHitList_l97d3f8 hits;
    if (Query(tree, body->mask, collider->shape, BuildTranslationMatrixFromVec3(at), &hits)) {
        if (hits.count < 3) {
            Vector3 sum(0.0f, 0.0f, 0.0f);
            for (const UnkHitRecord_l97d3f8& hit : hits) {
                sum.x += hit.point.x;
                sum.y += hit.point.y;
                sum.z += hit.point.z;
            }
            // Step to the side of the line to the target that the hits are not on.
            f32 turn;
            {
                CVector3D offset = ToCVector3D(sum) / static_cast<f32>(hits.count) - at;
                CVector2D to_hits;
                fn_710007b430(&to_hits, &offset);
                turn = to_target.x * to_hits.y - to_target.y * to_hits.x;
            }
            CVector3D side =
                Normalized(Cross(UnkVector2_l97d3f8(to_target).To3D(), CVector3D{0.0f, 0.0f, 1.0f} * turn));
            CVector3D velocity = Scaled_l97d3f8(side, GrappleTunable().field_0x48);
            CVector3D step = Scaled_l97d3f8(velocity, aim->scale);
            MoveTo(body, body->pos + step);
        }
    }
}

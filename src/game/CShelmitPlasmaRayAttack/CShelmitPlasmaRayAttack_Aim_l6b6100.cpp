// CShelmitPlasmaRayAttack's unit: finds the ray's collider in the owner's collision container and, when the
// ground under the owner is found through the collision tree, stretches the ray's segment shape from the
// owner to the hit and refreshes it; returns the collider.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVectorOps.h"
#include "game/CAbilityShinespark.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShelmitPlasmaRayAttack.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

extern u64 g_unk_710164a708;

// As src/game/CShelmitPlasmaRayAttack/CShelmitPlasmaRayAttack_Ray_ovb0126.cpp declares them.
struct UnkRayCollider_ovb0126;
struct UnkRayAttack_ovb0126;

using base::math::CVector2D;
using base::math::CVector3D;

// A counted reference, released when the count drops to zero.
struct UnkRayRef_l6b6100 {
    base::RefCounted* ptr;

    UnkRayRef_l6b6100() : ptr(nullptr) {}
    ~UnkRayRef_l6b6100() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkRayVec_l6b6100 {
    f32 x, y, z;
    UnkRayVec_l6b6100() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkRayHit_l6b6100 {
    UnkRayRef_l6b6100 object;
    UnkRayRef_l6b6100 field_0x8;
    s32 id;
    UnkRayVec_l6b6100 point;
    UnkRayVec_l6b6100 field_0x20;
    UnkRayVec_l6b6100 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkRayHit_l6b6100() : id(-1), fraction(0), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkRayHit_l6b6100) == 0x48, "UnkRayHit_l6b6100 layout");

struct UnkRayQuery_l6b6100 {
    void** vtable;
    UnkRayHit_l6b6100 hit;
    bool field_0x50;

    UnkRayQuery_l6b6100() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkRayQuery_l6b6100() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment the tree is probed with: its two ends and the direction between them.
struct UnkRaySegment_l6b6100 {
    CVector2D start;
    CVector2D end;
    CVector2D dir;

    UnkRaySegment_l6b6100(const CVector2D& a, const CVector2D& b) : start(a), end(b) {
        dir.x = b.x - a.x;
        dir.y = b.y - a.y;
    }
};

// The collider's shape; kind 4 is a segment whose ends are at +0xa8 and +0xb0.
struct UnkRayShape_l6b6100 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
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
    virtual void Refresh();
    u8 pad_0x8[0xa0];
    CVector2D from;  // 0xa8
    CVector2D to;    // 0xb0
};

struct UnkRayColliderObj_l6b6100 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Update();
    u8 pad_0x8[0x150];
    UnkRayShape_l6b6100* shape;  // 0x158
};

struct UnkRayMovement_l6b6100 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkRayOwner_l6b6100 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b0];
    UnkRayMovement_l6b6100* movement;  // 0x218
    u8 pad_0x220[0x8];
    void* model;  // 0x228
    u8 pad_0x230[0x70];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkRayAttack_l6b6100 {
    u8 pad_0x0[0x8];
    UnkRayOwner_l6b6100* owner;  // 0x8
};

inline CVector3D Add_l6b6100(const CVector3D& a, const CVector3D& b) {
    CVector3D r = {a.x + b.x, a.y + b.y, a.z + b.z};
    return r;
}

inline CVector2D Add_l6b6100(const CVector2D& a, const CVector2D& b) {
    CVector2D r = {a.x + b.x, a.y + b.y};
    return r;
}

inline CVector3D Pos_l6b6100(const UnkRayOwner_l6b6100* owner) {
    CVector3D pos = {owner->x, owner->y, owner->z};
    return pos;
}

// Moves the position to where the owner's model puts it, when it has one.
inline void AdjustToModel_l6b6100(UnkRayOwner_l6b6100* owner, CVector3D* pos) {
    if (owner && owner->model)
        fn_710117364c(owner->model, &g_unk_710164a708, reinterpret_cast<UnkGrappleAnswer_b50*>(pos));
}

// The long segment straight down from `pos`.
inline UnkRaySegment_l6b6100 SegmentDown_l6b6100(const CVector3D& pos) {
    CVector2D start = {pos.x, pos.y};
    return UnkRaySegment_l6b6100(start, Add_l6b6100(start, CVector2D{0.0f, -5000.0f}));
}

// Probes the tree along the segment.
inline bool Probe_l6b6100(UnkTree* tree, u32 mask, const UnkRaySegment_l6b6100& segment,
                          UnkRayQuery_l6b6100* query) {
    return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), query, 2);
}

inline void SetSegment_l6b6100(UnkRayShape_l6b6100* shape, CVector2D from, CVector2D to) {
    UnkRayShape_l6b6100* segment = shape->GetKind() == 4 ? shape : nullptr;
    segment->from = from;
    segment->to = to;
    segment->Refresh();
}

UnkRayCollider_ovb0126* fn_71006b6100(UnkRayAttack_ovb0126* attack) {
    UnkRayAttack_l6b6100* self = reinterpret_cast<UnkRayAttack_l6b6100*>(attack);
    UnkRayOwner_l6b6100* owner = self->owner;
    if (!owner || !owner->collision)
        return nullptr;
    UnkRayColliderObj_l6b6100* collider = reinterpret_cast<UnkRayColliderObj_l6b6100*>(fn_71008640a4(
        owner->collision, reinterpret_cast<const base::global::CStrId*>(g_unk_7172706938)));
    if (!collider)
        return nullptr;

    bool placed = false;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
    if (tree) {
        UnkRayOwner_l6b6100* owner = self->owner;
        u32 mask = owner->movement->mask;
        UnkRayQuery_l6b6100 query;
        CVector3D pos = Add_l6b6100(Pos_l6b6100(owner), CVector3D{0.0f, -50.0f, 0.0f});
        AdjustToModel_l6b6100(owner, &pos);
        if (Probe_l6b6100(tree, mask, SegmentDown_l6b6100(pos), &query)) {
            CVector2D to;
            {
                CVector3D end = Add_l6b6100(*reinterpret_cast<const CVector3D*>(&query.hit.point),
                                            CVector3D{-5.0f, 0.0f, 0.0f});
                fn_710007b430(&to, &end);
            }
            CVector2D from;
            {
                CVector3D start = Add_l6b6100(pos, CVector3D{5.0f, 0.0f, 0.0f});
                fn_710007b430(&from, &start);
            }
            SetSegment_l6b6100(collider->shape, to, from);
            collider->Update();
            placed = true;
        }
    }
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), placed);
    return reinterpret_cast<UnkRayCollider_ovb0126*>(collider);
}

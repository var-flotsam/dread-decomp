// CTentacle's unit: rebuilds the tentacle's collider for this frame: one rectangle per pair of joints, a quad that
// joins it to the segment's previous rectangle, and one more rectangle past the last joint.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CTentacle.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkPartsRecord.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

extern "C" f32 sqrtf(f32 x);

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygonArray_l295550;
struct UnkPolygon_l295550;
struct UnkTentacleRange_ovb0132;

bool fn_710070a5f8(void* self, f32 width, const CVector3D* a, const CVector3D* b, const UnkTentacleRange_ovb0132* range,
                   void* sink);

// A collision shape; kind 16 is a collection of polygons.
struct UnkShape_l709f20 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();  // vf_0x18
};

struct UnkCollider_l709f20 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();

    u8 pad_0x8[0x150];
    UnkShape_l709f20* shape;  // 0x158
};

struct UnkTentacleOwner_l709f20 {
    u8 pad_0x0[0x228];
    UnkEntity* model;  // 0x228
    u8 pad_0x230[0x70];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkJoint_l709f20 {
    u8 pad_0x0[0x30];
    u64 bone;  // 0x30: its id in the model
};

struct UnkTentacle_l709f20 {
    void** vtable;
    base::global::CStrId name;  // 0x8: the collider's
    UnkJoint_l709f20** joints;  // 0x10
    u32 joint_count;            // 0x18
    u8 pad_0x1c[0x1c];
    f32 fExtraNodeLengthFactor;  // 0x38: how far past the last joint it reaches, in joint distances
    bool join_frames;            // 0x3c: also covers what each segment swept since the previous frame
};

// The collider's polygons as they were before this frame.
struct UnkPolygonsCopy_l709f20 {
    char shape[0xa8];
    UnkTileOutline* polygons;  // 0xa8
    u32 count;                 // 0xb0
    u8 pad_0xb4[0x74];

    explicit UnkPolygonsCopy_l709f20(const UnkTileOutlines* from) {
        CPolygonCollectionShape_CopyConstruct(shape, reinterpret_cast<const char*>(from));
    }
    ~UnkPolygonsCopy_l709f20() { fn_7100d62bd8(this); }

    const UnkTileOutline& operator[](u32 index) {
        return *reinterpret_cast<const UnkTileOutline*>(
            fn_7100295550(reinterpret_cast<UnkPolygonArray_l295550*>(&polygons), index));
    }
};
static_assert(sizeof(UnkPolygonsCopy_l709f20) == 0x128, "UnkPolygonsCopy_l709f20 layout");

// Where a bone stands; starts as the identity.
struct UnkBonePlace_l709f20 {
    f32 m[16] = {};

    UnkBonePlace_l709f20() { m[0] = m[5] = m[10] = m[15] = 1.0f; }

    CVector3D Position() const { return {m[3], m[7], m[11]}; }
    CVector3D Axis() const { return {m[0], m[4], m[8]}; }
};

// Finds where the joint's bone stands in the model.
inline bool FindJoint(UnkEntity* model, const UnkJoint_l709f20* joint, UnkBonePlace_l709f20* out) {
    const u64 bone = joint->bone;
    return fn_71011735e8(model, &bone, reinterpret_cast<base::math::Matrix44*>(out), 0);
}

inline void CopyOutline(UnkTileOutline& to, const UnkTileOutline& from) {
    to.field_0x28 = from.field_0x28;
    to.field_0x2c = from.field_0x2c;
    to.field_0x2d = true;
    fn_710011dac0(reinterpret_cast<UnkPartsRecord*>(&to), reinterpret_cast<const UnkPartsRecord*>(&from));
    to.field_0x40 = from.field_0x40;
}

// How many edges the outline has: an open one lacks the edge back to its first point.
inline u32 EdgeCount(const UnkTileOutline& outline) {
    return reinterpret_cast<const UnkPolygon108&>(outline).EdgeCount();
}

// The middle of the outline's edge that starts at point `index`.
inline CVector2D EdgeMiddle(const UnkTileOutline& outline, u32 index) {
    const UnkTilePoint* points = outline.points.data;
    const UnkTilePoint& next = index + 1 == outline.points.count ? points[0] : points[index + 1];
    const UnkSegment2D edge(reinterpret_cast<const CVector2D&>(points[index]), reinterpret_cast<const CVector2D&>(next));
    return {(edge.start.x + edge.end.x) * 0.5f, (edge.start.y + edge.end.y) * 0.5f};
}

inline void AddPoint(UnkTileOutline& outline, const CVector3D& point) {
    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(const_cast<CVector3D*>(&point)));
}

inline void Flatten(CVector2D& flat, const CVector3D& v) {
    fn_710007b430(&flat, &v);
}

// Adds to `outline` the rectangle from `start` to `end`, unless it lies outside `range`.
inline bool AddSegment(UnkTentacle_l709f20* self, f32 width, const CVector3D& start, const CVector3D& end,
                       const UnkTentacleRange_ovb0132* range, UnkTileOutline& outline) {
    return fn_710070a5f8(self, width, &start, &end, range, &outline);
}

inline void AddPolygon(UnkTileOutlines* polygons, UnkTileOutline& outline) {
    fn_7100119f98(&outline, true);
    fn_7100d62d40(polygons, &outline);
}

u32 fn_7100709f20(UnkHydrogigaTarget_b62a3* target, UnkHydrogigaOwner_b62a3* owner_, UnkHydrogigaKey_b62a3* key,
                   f32 width) {
    auto* self = reinterpret_cast<UnkTentacle_l709f20*>(target);
    auto* owner = reinterpret_cast<UnkTentacleOwner_l709f20*>(owner_);
    auto* range = reinterpret_cast<const UnkTentacleRange_ovb0132*>(key);
    if (!owner || !owner->collision)
        return false;
    auto* collider = reinterpret_cast<UnkCollider_l709f20*>(fn_71008640a4(owner->collision, &self->name));
    if (!collider)
        return false;
    UnkShape_l709f20* shape = collider->shape;
    if (!shape)
        return false;
    auto* polygons = reinterpret_cast<UnkTileOutlines*>(shape->GetKind() == 16 ? shape : nullptr);
    UnkEntity* model = owner->model;
    if (!polygons || !model)
        return false;

    UnkPolygonsCopy_l709f20 before(polygons);
    fn_7100d633ec(polygons);
    UnkBonePlace_l709f20 from;
    UnkBonePlace_l709f20 to;
    bool found_from = false;
    bool found_to = false;
    bool complete = true;
    for (s32 i = 0; i < static_cast<s32>(self->joint_count) - 1; ++i) {
        UnkTileOutline outline;
        found_from = FindJoint(model, self->joints[i], &from);
        found_to = FindJoint(model, self->joints[i + 1], &to);
        if (!(found_from && found_to)) {
            complete = false;
            continue;
        }
        if (!AddSegment(self, width, from.Position(), to.Position(), range, outline))
            continue;
        AddPolygon(polygons, outline);
        if (!self->join_frames || before.count == 0)
            continue;
        UnkTileOutline old;
        if (self->joint_count * 2 - 2 == before.count)
            CopyOutline(old, before[i * 2]);
        else if (self->joint_count - 1 == before.count)
            CopyOutline(old, before[i]);
        if (EdgeCount(old) == 4) {
            const CVector2D old_start = EdgeMiddle(old, 0);
            const CVector2D old_end = EdgeMiddle(old, 2);
            CVector2D new_start;
            CVector2D new_end;
            Flatten(new_start, from.Position());
            Flatten(new_end, to.Position());
            UnkTileOutline swept;
            AddPoint(swept, {old_start.x, old_start.y, 0.0f});
            AddPoint(swept, {old_end.x, old_end.y, 0.0f});
            AddPoint(swept, {new_end.x, new_end.y, 0.0f});
            AddPoint(swept, {new_start.x, new_start.y, 0.0f});
            AddPolygon(polygons, swept);
        }
    }

    if (self->joint_count >= 2 && found_to && found_from && self->fExtraNodeLengthFactor > 0.001f) {
        CVector2D flat;
        Flatten(flat, to.Position() - from.Position());
        const f32 length = sqrtf(flat.x * flat.x + flat.y * flat.y);
        const CVector3D reach = to.Axis() * self->fExtraNodeLengthFactor;
        const CVector3D tip = {length * reach.x + to.m[3], length * reach.y + to.m[7], length * reach.z + to.m[11]};
        UnkTileOutline outline;
        if (AddSegment(self, width, to.Position(), tip, range, outline))
            AddPolygon(polygons, outline);
    }
    collider->vf_0x38();
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);
    return complete;
}

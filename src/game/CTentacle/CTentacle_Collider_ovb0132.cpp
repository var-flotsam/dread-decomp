// build-flags: debug-info
// CTentacle's unit (tools/tu_map.py unit 1133): a segment's corners (fn_710070a5f8) and the tentacle's
// collider, recreated and enabled (fn_7100709c8c) and rebuilt from its nodes (fn_7100709f20).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CCollisionComponent.h"
#include "game/UnkTU108.h"
#include "types.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CTentacle.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkPartsRecord.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "reflected/CTentacle.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkVec3_71003e6530;

struct UnkTentacleRange_ovb0132 {
    f32 min;
    f32 max;
};

static inline void AddCorner(void* sink, CVector3D& point, f32 x, f32 y) {
    point.x = x;
    point.y = y;
    point.z = 0.0f;
    fn_7100118b94(sink, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// When the segment from `a` to `b` overlaps `range` in z, adds to `sink` the four corners of the
// rectangle of the given width around the segment's projection.
bool fn_710070a5f8(void* self, f32 width, const CVector3D* a, const CVector3D* b, const UnkTentacleRange_ovb0132* range,
                   void* sink) {
    f32 za = a->z;
    f32 zb = b->z;
    if (!((za < zb ? za : zb) <= range->max))
        return false;
    if (!((za > zb ? za : zb) >= range->min))
        return false;
    CVector2D pa;
    CVector2D pb;
    CVector3D point;
    fn_710007b430(&pa, a);
    fn_710007b430(&pb, b);
    f32 dx = pb.x - pa.x;
    f32 dy = pb.y - pa.y;
    f32 len = __builtin_sqrtf(dx * dx + dy * dy);
    if (len != 0.0f) {
        dx /= len;
        dy /= len;
    }
    f32 wy = dy * width;
    f32 wx = dx * width;
    f32 nx = wy * 0.5f;
    f32 ny = wx * -0.5f;
    f32 x0 = pa.x + nx, y0 = ny + pa.y;
    f32 x1 = pa.x - nx, y1 = pa.y - ny;
    f32 x2 = pb.x - nx, y2 = pb.y - ny;
    f32 x3 = nx + pb.x, y3 = ny + pb.y;
    AddCorner(sink, point, x0, y0);
    AddCorner(sink, point, x1, y1);
    AddCorner(sink, point, x2, y2);
    AddCorner(sink, point, x3, y3);
    return true;
}

using base::global::CStrId;

using UnkTentacleCreateCollider_ovb0132 = UnkCollisionObject* (*)(UnkCollisionContainer*, const CStrId*,
                                                                  const CStrId*, const CStrId*, const CStrId*, u32,
                                                                  u32, u32, void*, s32, void*, s32, void*, s32,
                                                                  bool, bool, bool);

// An empty string id: the pool's empty string, the pool created on first use.
struct UnkTentacleEmptyId_ovb0132 {
    base::global::StringPoolEntry* data;

    UnkTentacleEmptyId_ovb0132() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    ~UnkTentacleEmptyId_ovb0132() { reinterpret_cast<CStrId*>(this)->~CStrId(); }
};

struct UnkTentacleOwner_ovb0132 {
    u8 pad_0x0[0x228];
    UnkEntity* field_0x228;
    u8 pad_0x230[0x70];
    UnkCollisionContainer* collision;  // +0x2a0
};

struct UnkTentacleCollider_ovb0132 {
    void** vtable;
    CStrId name;  // +0x8
};

// (Re)creates the collider named at +0x8 in the owner's collision container (the old one is removed
// first) and enables it.
UnkCollisionObject* fn_7100709c8c(UnkTentacleCollider_ovb0132* self, UnkTentacleOwner_ovb0132* owner,
                                  const CStrId* group, u32 flags) {
    if (!owner)
        return nullptr;
    UnkCollisionContainer* collision = owner->collision;
    if (!collision)
        return nullptr;
    if (UnkCollisionObject* old = fn_71008640a4(collision, &self->name))
        fn_7100863e04(collision, old);
    UnkCollisionObject* collider;
    {
        UnkTentacleEmptyId_ovb0132 none;
        const CStrId* type = &GameManagerIdTable().field_0x1f98;  // "POLYCOLLECTION2D"
        UnkTentacleCreateCollider_ovb0132 create =
            (*reinterpret_cast<UnkTentacleCreateCollider_ovb0132**>(collision))[0x168 / 8];
        collider = create(collision, &self->name, group, reinterpret_cast<const CStrId*>(&none), type, flags, 0, 1, nullptr, -1, nullptr, -1,
                          nullptr, -1, false, false, true);
    }
    if (collider)
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), false);
    return collider;
}

struct UnkShape_l709f20 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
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

// The collider's polygons as they were before the rebuild.
struct UnkPolygonsCopy_l709f20 {
    char shape[0xa8];
    UnkTileOutline* polygons;  // 0xa8
    u32 count;                 // 0xb0
    u8 pad_0xb4[0x6c];

    explicit UnkPolygonsCopy_l709f20(const UnkTileOutlines* from) {
        CPolygonCollectionShape_CopyConstruct(shape, reinterpret_cast<const char*>(from));
    }
    ~UnkPolygonsCopy_l709f20() { fn_7100d62bd8(this); }

    const UnkTileOutline& operator[](u32 index) {
        return *reinterpret_cast<const UnkTileOutline*>(
            fn_7100295550(reinterpret_cast<UnkPolygonArray_l295550*>(&polygons), index));
    }
};
static_assert(sizeof(UnkPolygonsCopy_l709f20) == 0x120, "UnkPolygonsCopy_l709f20 layout");

// Where a bone stands; starts as the identity.
struct UnkBonePlace_l709f20 {
    f32 m[16] = {};

    UnkBonePlace_l709f20() { m[0] = m[5] = m[10] = m[15] = 1.0f; }

    CVector3D Position() const { return {m[3], m[7], m[11]}; }
    CVector3D Axis() const { return {m[0], m[4], m[8]}; }
};

// Finds where the node stands in the model.
inline bool FindNode(UnkEntity* model, const CStrId& node, UnkBonePlace_l709f20* out) {
    const u64 key = node.data->Key();
    return fn_71011735e8(model, &key, reinterpret_cast<base::math::Matrix44*>(out), 0);
}

inline void CopyOutline(UnkTileOutline& to, const UnkTileOutline& from) {
    to.field_0x28 = from.field_0x28;
    to.field_0x2c = from.field_0x2c;
    to.field_0x2d = true;
    fn_710011dac0(reinterpret_cast<UnkPartsRecord*>(&to), reinterpret_cast<const UnkPartsRecord*>(&from));
    to.field_0x40 = from.field_0x40;
}

// How many edges the outline has: an open one lacks the edge back to its first point.
inline u32 OutlineEdgeCount(const UnkTileOutline& outline) {
    return reinterpret_cast<const UnkPolygon108&>(outline).EdgeCount();
}

// The middle of the outline's edge that starts at point `index`.
inline CVector2D EdgeMiddle(const UnkTileOutline& outline, u32 index) {
    const UnkTilePoint* points = outline.points.data;
    const UnkTilePoint* next = index + 1 == outline.points.count ? points : points + index + 1;
    const UnkSegment2D edge(reinterpret_cast<const CVector2D&>(points[index]),
                            reinterpret_cast<const CVector2D&>(*next));
    return {(edge.start.x + edge.end.x) * 0.5f, (edge.start.y + edge.end.y) * 0.5f};
}

inline void AddOutlinePoint(UnkTileOutline& outline, const CVector3D& point) {
    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(const_cast<CVector3D*>(&point)));
}

inline void FlattenTo(CVector2D& flat, const CVector3D& v) {
    fn_710007b430(&flat, &v);
}

// Adds to `outline` the rectangle from `start` to `end`, unless it lies outside `range`.
inline bool AddSegmentOutline(CTentacle* self, f32 width, const CVector3D& start, const CVector3D& end,
                              const UnkTentacleRange_ovb0132* range, UnkTileOutline& outline) {
    return fn_710070a5f8(self, width, &start, &end, range, &outline);
}

inline void AddPolygon(UnkTileOutlines* polygons, UnkTileOutline& outline) {
    fn_7100119f98(&outline, true);
    fn_7100d62d40(polygons, &outline);
}

inline CVector3D ScaledVector(const CVector3D& v, f32 s) {
    CVector3D result = {v.x * s, v.y * s, v.z * s};
    return result;
}

inline CVector3D SumOf(const CVector3D& a, const CVector3D& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

// Rebuilds the tentacle's collider: the outline of each pair of neighbouring nodes, with bAllowTrail also a quad
// that joins it to the outline the collider had there, and one outline past the last node. Returns false when a
// node was not found.
u32 fn_7100709f20(UnkHydrogigaTarget_b62a3* target, UnkHydrogigaOwner_b62a3* owner_, UnkHydrogigaKey_b62a3* key,
                   f32 width) {
    auto* self = reinterpret_cast<CTentacle*>(target);
    auto* owner = reinterpret_cast<UnkTentacleOwner_ovb0132*>(owner_);
    auto* range = reinterpret_cast<const UnkTentacleRange_ovb0132*>(key);
    if (!owner || !owner->collision)
        return false;
    auto* collider = reinterpret_cast<UnkCollider_l709f20*>(fn_71008640a4(owner->collision, &self->sName));
    if (!collider)
        return false;
    UnkShape_l709f20* shape = collider->shape;
    if (!shape)
        return false;
    auto* polygons = reinterpret_cast<UnkTileOutlines*>(shape->vf_0x18() == 16 ? shape : nullptr);
    UnkEntity* model = owner->field_0x228;
    if (!polygons || !model)
        return false;

    bool complete = true;
    {
        UnkPolygonsCopy_l709f20 before(polygons);
        fn_7100d633ec(polygons);
        UnkBonePlace_l709f20 from;
        UnkBonePlace_l709f20 to;
        bool found_to = false;
        bool found_from = false;
        for (s32 i = 0; i < static_cast<s32>(self->tTentacleNodes.count) - 1; ++i) {
            UnkTileOutline outline;
            found_from = FindNode(model, self->tTentacleNodes.data[i], &from);
            found_to = FindNode(model, self->tTentacleNodes.data[i + 1], &to);
            if (!(found_from && found_to)) {
                complete = false;
                continue;
            }
            if (!AddSegmentOutline(self, width, from.Position(), to.Position(), range, outline))
                continue;
            AddPolygon(polygons, outline);
            if (!self->bAllowTrail || before.count == 0)
                continue;
            UnkTileOutline old;
            if (before.count == self->tTentacleNodes.count * 2 - 2)
                CopyOutline(old, before[i * 2]);
            else if (before.count == self->tTentacleNodes.count - 1)
                CopyOutline(old, before[i]);
            if (OutlineEdgeCount(old) == 4) {
                const CVector2D old_start = EdgeMiddle(old, 0);
                const CVector2D old_end = EdgeMiddle(old, 2);
                CVector2D new_start;
                CVector2D new_end;
                FlattenTo(new_start, from.Position());
                FlattenTo(new_end, to.Position());
                UnkTileOutline swept;
                AddOutlinePoint(swept, {old_start.x, old_start.y, 0.0f});
                AddOutlinePoint(swept, {old_end.x, old_end.y, 0.0f});
                AddOutlinePoint(swept, {new_end.x, new_end.y, 0.0f});
                AddOutlinePoint(swept, {new_start.x, new_start.y, 0.0f});
                AddPolygon(polygons, swept);
            }
        }

        CVector2D flat;
        CVector3D tip;
        if (self->fExtraNodeLengthFactor > 0.001f && found_from && found_to && self->tTentacleNodes.count >= 2) {
            FlattenTo(flat, to.Position() - from.Position());
            const f32 length = sqrtf(flat.x * flat.x + flat.y * flat.y);
            tip = ScaledVector(ScaledVector(to.Axis(), self->fExtraNodeLengthFactor), length);
            tip = SumOf(tip, to.Position());
            UnkTileOutline outline;
            if (AddSegmentOutline(self, width, to.Position(), tip, range, outline))
                AddPolygon(polygons, outline);
        }
        collider->vf_0x38();
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);
    }
    return complete;
}

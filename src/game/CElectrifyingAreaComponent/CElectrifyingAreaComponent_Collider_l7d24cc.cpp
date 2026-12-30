// CElectrifyingAreaComponent's unit (tools/tu_map.py unit 1236): gives the area its collider: works the area's
// shape out if that has not been done, hands a copy of it to the collider (created when there is none) and
// has the owner's area effect lay its path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU108.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkRefl_fn_71007d229c;
template <>
ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71007d229c>(void*);

// A 2D polygon: its vertices, whether it is closed, and a bounding box kept up to date lazily
// (the 0x48-byte layout of src/base/spatial/UnkPolygon2D.cpp).
struct UnkAreaPolygon_ov110 {
    base::global::CRntVector<CVector3D> vertices{7};
    u32 field_0x28 = 0;
    bool closed = false;    // 0x2c
    bool box_dirty = true;  // 0x2d
    f32 box_min_x = 3.4028235e38f;
    f32 box_min_y = 3.4028235e38f;
    f32 box_max_x = -3.4028235e38f;
    f32 box_max_y = -3.4028235e38f;
    u32 field_0x40 = 0;

    ~UnkAreaPolygon_ov110() { vertices.Free(); }
};
static_assert(sizeof(UnkAreaPolygon_ov110) == 0x48, "UnkAreaPolygon_ov110 layout");

// The area's shape: an outer polygon and an inner one.
struct UnkAreaShape_ov110 {
    UnkAreaPolygon_ov110 outer;
    UnkAreaPolygon_ov110 inner;
    u32 field_0x90 = 0;
};

struct UnkElectrifyingArea_ov110;
void fn_71007d1a74(UnkElectrifyingArea_ov110* self, void* arg, bool* inside, UnkAreaShape_ov110* shape);

// A collider's shape; kind 0x10 is a set of polygon outlines.
struct UnkAreaColliderShape_l7d24cc {
    void** vtable;
    s32 Kind() { return reinterpret_cast<s32 (*)(UnkAreaColliderShape_l7d24cc*)>(vtable[0x18 / 8])(this); }
};

struct UnkAreaCollider_l7d24cc {
    void** vtable;
    u8 pad_0x8[0x150];
    UnkAreaColliderShape_l7d24cc* shape;  // 0x158

    void vf_0x38() { reinterpret_cast<void (*)(UnkAreaCollider_l7d24cc*)>(vtable[0x38 / 8])(this); }
};

using UnkAreaCreateCollider_l7d24cc = UnkAreaCollider_l7d24cc* (*)(UnkCollisionContainer*, const CStrId*, const CStrId*,
                                                                  const CStrId*, const CStrId*, u32, u32, u32, void*,
                                                                  s32, void*, s32, void*, s32, bool, bool, bool);

struct UnkAreaOwner_l7d24cc {
    u8 pad_0x0[0x64];
    f32 z;  // 0x64
    u8 pad_0x68[0x238];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkElectrifyingArea_l7d24cc {
    u8 pad_0x0[0x30];
    UnkAreaOwner_l7d24cc* owner;  // 0x30
    u8 pad_0x38[0x5];
    bool shape_ready;  // 0x3d
    u8 pad_0x3e[0x2];
    u8 field_0x40[0x40];
    UnkAreaShape_ov110 shape;  // 0x80
};
static_assert(__builtin_offsetof(UnkElectrifyingArea_l7d24cc, shape) == 0x80, "UnkElectrifyingArea_l7d24cc layout");

struct UnkPathSelf_l802df0;
struct UnkPathPoints_l802df0;
struct UnkAreaFXComponent_ovb0081;
struct UnkVector3List_l803044;

// A position or a rotation of the lists, zero until it is set.
struct UnkPathVec_l802df0 {
    f32 x;
    f32 y;
    f32 z;

    UnkPathVec_l802df0() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkPathVec_l802df0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

using UnkPathList_l802df0 = base::FixedVector<UnkPathVec_l802df0, 400>;

void fn_7100802df0(UnkPathSelf_l802df0* self, UnkPathPoints_l802df0* points, UnkPathList_l802df0* positions,
                   UnkPathList_l802df0* rotations, u32 count, f32 z, f32 scale);
void fn_7100803044(UnkAreaFXComponent_ovb0081* self, const UnkVector3List_l803044* positions,
                   const UnkVector3List_l803044* rotations, f32 scale);

static inline void CopyPolygon_l7d24cc(UnkAreaPolygon_ov110& to, const UnkAreaPolygon_ov110& from) {
    to.field_0x28 = from.field_0x28;
    to.closed = from.closed;
    to.box_dirty = true;
    fn_710011dac0(reinterpret_cast<UnkPartsRecord*>(&to), reinterpret_cast<const UnkPartsRecord*>(&from));
    to.field_0x40 = from.field_0x40;
}

// The collider's polygon outlines, or null when its shape is of another kind.
static inline UnkTileOutlines* Outlines_l7d24cc(UnkAreaCollider_l7d24cc* collider) {
    UnkAreaColliderShape_l7d24cc* shape = collider->shape;
    return reinterpret_cast<UnkTileOutlines*>(shape && shape->Kind() == 0x10 ? shape : nullptr);
}

void fn_71007d24cc(char* component) {
    UnkElectrifyingArea_l7d24cc* self = reinterpret_cast<UnkElectrifyingArea_l7d24cc*>(component);
    UnkCollisionContainer* collision = self->owner->collision;
    if (!collision)
        return;

    UnkAreaShape_ov110 shape;
    if (!self->shape_ready) {
        UnkAreaShape_ov110* area_shape = &self->shape;
        fn_71007d1a74(reinterpret_cast<UnkElectrifyingArea_ov110*>(self), self->field_0x40, &self->shape_ready, area_shape);
    }
    // The outer polygon, then the inner one after it.
    const UnkAreaPolygon_ov110* from = &self->shape.outer;
    for (UnkAreaPolygon_ov110* to = &shape.outer; to != &shape.outer + 2; ++to, ++from)
        CopyPolygon_l7d24cc(*to, *from);
    shape.field_0x90 = self->shape.field_0x90;

    UnkAreaCollider_l7d24cc* collider = reinterpret_cast<UnkAreaCollider_l7d24cc*>(
        fn_71008640a4(collision, &GameManagerIdTable().field_0xec8));
    if (collider) {
        fn_7100d633ec(Outlines_l7d24cc(collider));
    } else {
        const CStrId* name = &GameManagerIdTable().field_0xec8;
        const CStrId* alias = &GameManagerIdTable().field_0xec8;
        CStrId type;
        const CStrId* group = &GameManagerIdTable().field_0x1f98;
        collider = (*reinterpret_cast<UnkAreaCreateCollider_l7d24cc**>(collision))[0x168 / 8](
            collision, name, alias, &type, group, 0x100, 0, 1, nullptr, -1, nullptr, -1, nullptr, -1, false, false, true);
    }
    if (!collider)
        return;
    fn_7100d62d40(Outlines_l7d24cc(collider), reinterpret_cast<UnkTileOutline*>(&shape));
    collider->vf_0x38();
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);

    if (ReflectedObject* effect = base::reflection::refl_FindTyped<UnkRefl_fn_71007d229c>(self->owner)) {
        UnkPathList_l802df0 positions;
        UnkPathList_l802df0 rotations;
        fn_7100802df0(reinterpret_cast<UnkPathSelf_l802df0*>(effect),
                      reinterpret_cast<UnkPathPoints_l802df0*>(&shape.inner),
                      &positions, &rotations, shape.field_0x90, self->owner->z, 1.0f);
        fn_7100803044(reinterpret_cast<UnkAreaFXComponent_ovb0081*>(effect),
                      reinterpret_cast<const UnkVector3List_l803044*>(&positions),
                      reinterpret_cast<const UnkVector3List_l803044*>(&rotations), 1.0f);
    }
}

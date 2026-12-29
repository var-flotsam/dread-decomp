// CChozoCommanderZeroLaserGroundedAttack's unit (661): starts the laser. Creates its box collider along the way the
// owner's model aims, as long as the farther of its two edges reaches, and spawns an effect where each edge and each
// inner line of the laser hits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Matrix44;
using base::math::Vector3;

extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726c8da8;  // the laser collider's name
// The paths of the effects at the laser's inner lines and at its edges.
__attribute__((visibility("hidden"))) extern base::UnkStrIdMemberOf<g_file_path_pool> g_unk_71726c8db0;
__attribute__((visibility("hidden"))) extern base::UnkStrIdMemberOf<g_file_path_pool> g_unk_71726c8db8;
extern const u64 g_unk_71016496a0;  // the node the laser starts from

// A counted reference, released when the count drops to zero.
struct UnkLaserRef_l4472e4 {
    base::RefCounted* ptr;

    UnkLaserRef_l4472e4() : ptr(nullptr) {}
    ~UnkLaserRef_l4472e4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkLaserHit_l4472e4 {
    UnkLaserRef_l4472e4 object;
    UnkLaserRef_l4472e4 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkLaserHit_l4472e4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkLaserHit_l4472e4) == 0x48, "UnkLaserHit_l4472e4 layout");

struct UnkLaserQuery_l4472e4 {
    void** vtable;
    UnkLaserHit_l4472e4 hit;
    bool field_0x50;

    UnkLaserQuery_l4472e4() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkLaserQuery_l4472e4() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment the collision tree is probed with: its two ends and the vector between them.
struct UnkLaserSegment_l4472e4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkLaserSegment_l4472e4(const Vector3& from, const Vector3& to) {
        start.x = from.x;
        start.y = from.y;
        end.x = to.x;
        end.y = to.y;
        delta = end - start;
    }
};

// An oriented box in the plane: its centre, its two axes, its size and its angle.
struct UnkBox_l4472e4 {
    f32 center_x;  // 0x0
    f32 center_y;
    f32 axis_x[2];  // 0x8
    f32 axis_y[2];  // 0x10
    f32 length;     // 0x18
    f32 width;      // 0x1c
    f32 angle;      // 0x20
    u32 field_0x24;

    // A box of the given size, centred on the origin and turned by `angle_`.
    UnkBox_l4472e4(f32 length_, f32 width_, f32 angle_)
        : center_x(0.0f), center_y(0.0f), axis_x{cosf(angle_), sinf(angle_)}, axis_y{-sinf(angle_), cosf(angle_)},
          length(length_), width(width_), angle(angle_), field_0x24(0) {}

    UnkBox_l4472e4& operator=(const UnkBox_l4472e4& o) {
        center_x = o.center_x;
        center_y = o.center_y;
        axis_x[0] = o.axis_x[0];
        axis_x[1] = o.axis_x[1];
        axis_y[0] = o.axis_y[0];
        axis_y[1] = o.axis_y[1];
        length = o.length;
        width = o.width;
        field_0x24 = o.field_0x24;
        angle = o.angle;
        return *this;
    }
};

// A collider's shape; kind 0x40 is the box.
struct UnkShape_l4472e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // the shape's kind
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
    virtual void vf_0x70(const Vector3* center);
    virtual void vf_0x78();
    virtual void vf_0x80();
    u8 pad_0x8[0xa0];
};

struct UnkBoxShape_l4472e4 : UnkShape_l4472e4 {
    UnkBox_l4472e4 box;  // 0xa8

    void SetBox(const UnkBox_l4472e4& new_box) {
        box = new_box;
        vf_0x80();
    }
};
static_assert(__builtin_offsetof(UnkBoxShape_l4472e4, box) == 0xa8, "layout");

// The shape when it is a box.
static inline UnkBoxShape_l4472e4* AsBox(UnkShape_l4472e4* shape) {
    return shape && shape->vf_0x18() == 0x40 ? static_cast<UnkBoxShape_l4472e4*>(shape) : nullptr;
}

struct UnkCollider_l4472e4 {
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
    u8 pad_0x8[0x150];
    UnkShape_l4472e4* shape;  // 0x158
};

using UnkCreateCollider_l4472e4 = UnkCollider_l4472e4* (*)(UnkCollisionContainer*, const CStrId*, const CStrId*,
                                                           const CStrId*, const CStrId*, u32, u32, u32, void*, s32,
                                                           void*, s32, void*, s32, bool, bool, bool);

// An empty string id: the pool's empty string, the pool created on first use.
struct UnkEmptyId_l4472e4 {
    base::global::StringPoolEntry* data;

    UnkEmptyId_l4472e4() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    ~UnkEmptyId_l4472e4() { reinterpret_cast<CStrId*>(this)->~CStrId(); }
};

struct UnkLaserMovement_l4472e4 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8: the collision layers the movement stops at
};

struct UnkLaserStart_l4472e4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x68];
    base::global::CRntVector<UnkFxObject_ovb0041*> effects;  // 0x78
};
static_assert(__builtin_offsetof(UnkLaserStart_l4472e4, effects) == 0x78, "layout");

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Spawns the looping, reversed effect of `path`.
static inline UnkFxObject_ovb0041* SpawnFx(UnkModelManager* manager, const void* path, Vector3 position,
                                           Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

// Creates the laser's collider, registered under the laser's name.
static inline UnkCollider_l4472e4* CreateCollider(UnkCollisionContainer* collision) {
    UnkEmptyId_l4472e4 none;
    const CStrId* type = &GameManagerIdTable().field_0x19d0;
    UnkCreateCollider_l4472e4 create = (*reinterpret_cast<UnkCreateCollider_l4472e4**>(collision))[0x168 / 8];
    return create(collision, &g_unk_71726c8da8, &g_unk_71726c8da8, reinterpret_cast<const CStrId*>(&none), type, 0x100,
                  0, 0, nullptr, -1, nullptr, -1, nullptr, -1, false, false, true);
}

// The way the matrix's x axis points.
inline Vector3 AxisX_l4472e4(const Matrix44& m) { return Vector3(m.m[0], m.m[4], m.m[8]); }

inline Vector3 Translation_l4472e4(const Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }

// Probes the collision tree from `from` along `dir`.
inline bool Probe_l4472e4(UnkTree* tree, u32 mask, const Vector3& from, const Vector3& dir,
                          UnkLaserQuery_l4472e4& query) {
    UnkLaserSegment_l4472e4 segment(from, dir * 5000.0f + from);
    return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}

// The length of the longer of the laser's two edges.
inline f32 Reach_l4472e4(const Vector3& top, const Vector3& top_hit, const Vector3& bottom, const Vector3& bottom_hit) {
    if (DistanceSq(top, top_hit) >= DistanceSq(bottom, bottom_hit))
        return Length(top_hit - top);
    return Length(bottom_hit - bottom);
}

// The point `v` moved by the matrix.
static inline Vector3 Transformed(const Matrix44& m, const Vector3& v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &v);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71004472e4(UnkLaserStart_l4472e4* self) {
    auto* movement = static_cast<UnkLaserMovement_l4472e4*>(self->owner->field_0x218);
    void* effects = self->owner->field_0x280;
    if (!movement || !effects)
        return;
    if (fn_71008640a4(self->owner->field_0x2a0, &g_unk_71726c8da8))
        return;
    UnkCollider_l4472e4* collider = CreateCollider(self->owner->field_0x2a0);
    if (!collider)
        return;

    UnkActor* owner = self->owner;
    Vector3 pos = reinterpret_cast<const Transform*>(owner->field_0x38)->GetTranslation();
    Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(owner->field_0x228), &g_unk_71016496a0, &m, 0))
        pos = Translation_l4472e4(m);
    Vector3 dir = AxisX_l4472e4(m);

    Vector3 right(dir.y, -dir.x, 0.0f);
    Vector3 left = -right;
    f32 angle = atan2f(dir.y, dir.x);
    // The way across the laser, upwards.
    Vector3 side = right;
    if (dir.x > 0.0f)
        side = left;
    const f32 width = 250.0f;
    const f32 inner_width = 100.0f;
    Vector3 top = pos + side * width * 0.5f;
    Vector3 bottom = pos - side * width * 0.5f;
    Vector3 inner_top = pos + side * inner_width * 0.5f;
    Vector3 inner_bottom = pos - side * inner_width * 0.5f;

    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);
    if (!tree)
        return;
    u32 mask = movement->mask;

    UnkLaserQuery_l4472e4 top_query;
    Vector3 top_hit = top;
    if (Probe_l4472e4(tree, mask, top, dir, top_query)) {
        top_hit = top_query.hit.point;
        top_hit.z = pos.z;
    }
    UnkLaserQuery_l4472e4 bottom_query;
    Vector3 bottom_hit = bottom;
    if (Probe_l4472e4(tree, mask, bottom, dir, bottom_query)) {
        bottom_hit = bottom_query.hit.point;
        bottom_hit.z = pos.z;
    }
    UnkLaserQuery_l4472e4 inner_top_query;
    Vector3 inner_top_hit = inner_top;
    if (Probe_l4472e4(tree, mask, inner_top, dir, inner_top_query)) {
        inner_top_hit = inner_top_query.hit.point;
        inner_top_hit.z = pos.z;
    }
    UnkLaserQuery_l4472e4 inner_bottom_query;
    Vector3 inner_bottom_hit = inner_bottom;
    if (Probe_l4472e4(tree, mask, inner_bottom, dir, inner_bottom_query)) {
        inner_bottom_hit = inner_bottom_query.hit.point;
        inner_bottom_hit.z = pos.z;
    }

    f32 length = Reach_l4472e4(top, top_hit, bottom, bottom_hit);
    Vector3 center = pos + dir * length * 0.5f;
    UnkBox_l4472e4 box(length, width, angle);
    AsBox(collider->shape)->SetBox(box);
    UnkBoxShape_l4472e4* shape = AsBox(collider->shape);
    // The centre in the owner's own space.
    Vector3 local = Transformed(
        fn_7100078314(&fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38))), center);
    shape->vf_0x70(&local);
    collider->vf_0x48();
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);

    self->effects.PushBack(
        SpawnFx(ModelManager(), &g_unk_71726c8db8, top_hit, Vector3(0.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f)));
    self->effects.PushBack(
        SpawnFx(ModelManager(), &g_unk_71726c8db8, bottom_hit, Vector3(0.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f)));
    self->effects.PushBack(SpawnFx(ModelManager(), &g_unk_71726c8db0, inner_top_hit, Vector3(0.0f, 0.0f, 0.0f),
                                   Vector3(1.0f, 1.0f, 1.0f)));
    self->effects.PushBack(SpawnFx(ModelManager(), &g_unk_71726c8db0, inner_bottom_hit, Vector3(0.0f, 0.0f, 0.0f),
                                   Vector3(1.0f, 1.0f, 1.0f)));
}

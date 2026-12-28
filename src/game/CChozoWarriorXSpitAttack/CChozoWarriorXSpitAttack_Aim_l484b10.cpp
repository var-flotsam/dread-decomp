// CChozoWarriorXSpitAttack's unit. While +0x48 is set: takes a start and a direction from the owner towards its
// target (or from the matrix fn_71011735e8 gives) and probes the tree along them, keeping what the query found.
// Otherwise builds an object and turns its box along the line kept.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/spatial/COBox2D.h"
#include "game/CAbilityShinespark.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

#include <math.h>

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Matrix44;
using base::math::Vector3;
using base::spatial::COBox2D;

struct UnkEntity;
extern const base::global::CStrId g_unk_71726cf1e0[] __attribute__((visibility("hidden")));
extern u64 g_unk_7101649880;

struct UnkSpitMovement_l484b10 {
    u8 pad_0x0[0x3c8];
    u32 field_0x3c8;
};

struct UnkSpitAttack_l484b10 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x38];
    bool field_0x48;  // 0x48
    u8 pad_0x49[0xf];
    f32 field_0x58;
    f32 field_0x5c;
    f32 distance;    // 0x60
    f32 field_0x64;
    Vector3 dir;     // 0x68
    Vector3 start;   // 0x74
    Vector3 field_0x80;
    Vector3 field_0x8c;
};
static_assert(__builtin_offsetof(UnkSpitAttack_l484b10, field_0x8c) == 0x8c, "layout");

// A counted reference, released when the count drops to zero.
struct UnkSpitRef_l484b10 {
    base::RefCounted* ptr;

    UnkSpitRef_l484b10() : ptr(nullptr) {}
    ~UnkSpitRef_l484b10() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkSpitHit_l484b10 {
    UnkSpitRef_l484b10 object;
    UnkSpitRef_l484b10 field_0x8;
    s32 field_0x10;
    Vector3 field_0x14;
    Vector3 field_0x20;
    Vector3 field_0x2c;
    f32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkSpitHit_l484b10()
        : field_0x10(-1), field_0x14(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), field_0x2c(0.0f, 0.0f, 0.0f),
          field_0x38(0), field_0x3c(0), field_0x40(0) {}
};
static_assert(sizeof(UnkSpitHit_l484b10) == 0x48, "UnkSpitHit_l484b10 layout");

struct UnkSpitQuery_l484b10 {
    void** vtable;
    UnkSpitHit_l484b10 hit;
    bool field_0x50;

    UnkSpitQuery_l484b10() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSpitQuery_l484b10() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment the tree is probed with: its two ends and the vector between them.
struct UnkSpitSegment_l484b10 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSpitSegment_l484b10(const CVector2D& a, const CVector2D& b) : start(a), end(b) {
        delta.x = b.x - a.x;
        delta.y = b.y - a.y;
    }
};

struct UnkSpitShape_l484b10 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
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
    virtual void vf_0x70(const Vector3* position);
    virtual void vf_0x78();
    virtual void vf_0x80();
    u8 pad_0x8[0xa0];
    COBox2D box;  // 0xa8
};

struct UnkSpitCollider_l484b10 {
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
    UnkSpitShape_l484b10* shape;  // 0x158
};

struct UnkSpitContainer_l484b10 {
    void** vtable;

    UnkSpitCollider_l484b10* vf_0x168(const CStrId& a, const CStrId& b, const CStrId& c, const CStrId& d, u32 e) {
        using Fn = UnkSpitCollider_l484b10* (*)(UnkSpitContainer_l484b10*, const CStrId&, const CStrId&,
                                                const CStrId&, const CStrId&, u32, u32, u32, void*, s32, void*, s32,
                                                void*, s32, bool, bool, bool);
        return reinterpret_cast<Fn>(vtable[0x168 / 8])(this, a, b, c, d, e, 0, 0, nullptr, -1,
                                                       nullptr, -1, nullptr, -1, false, false, true);
    }
};

static inline UnkSpitShape_l484b10* AsBox_l484b10(UnkSpitShape_l484b10* shape) {
    return shape->vf_0x18() == 0x40 ? shape : nullptr;
}

// The box of `size` around `center`, turned by `angle`.
static inline COBox2D TurnedBox_l484b10(const CVector2D& center, const CVector2D& size, f32 angle) {
    return COBox2D{center, {cosf(angle), sinf(angle)}, {-sinf(angle), cosf(angle)}, size, angle, 0.0f};
}

static inline void SetBox_l484b10(UnkSpitShape_l484b10* shape, const COBox2D& box) {
    shape->box.center = box.center;
    shape->box.axis_x = box.axis_x;
    shape->box.axis_y = box.axis_y;
    shape->box.size = box.size;
    shape->box.angle = box.angle;
    shape->box.offset = box.offset;
    shape->vf_0x80();
}

// Probes the tree along the segment.
static inline bool Probe_l484b10(UnkTree* tree, u32 mask, const UnkSpitSegment_l484b10& segment,
                                 UnkSpitQuery_l484b10* query) {
    return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), query, 2);
}

static inline Matrix44 Identity_l484b10() {
    Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

static inline Vector3 Pos_l484b10(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_7100484b10(UnkSpitAttack_l484b10* self) {
    if (self->field_0x48) {
        self->field_0x48 = false;
        UnkActor* target = fn_7100d7c990(self->owner);
        UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
        UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
        if (target && tree) {
            self->start = Pos_l484b10(self->owner);
            self->dir = Normalized(Pos_l484b10(target) - self->start);
            Matrix44 matrix = Identity_l484b10();
            if (fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_7101649880, &matrix, 0)) {
                self->start = Vector3(matrix.m[3], matrix.m[7], matrix.m[11]);
                self->dir = Vector3(matrix.m[0], matrix.m[4], matrix.m[8]);
            }
        }

        u32 mask = static_cast<UnkSpitMovement_l484b10*>(self->owner->field_0x218)->field_0x3c8;
        UnkSpitQuery_l484b10 query;
        CVector2D end = {self->dir.x * 5000.0f + self->start.x, self->dir.y * 5000.0f + self->start.y};
        CVector2D start = {self->start.x, self->start.y};
        if (Probe_l484b10(tree, mask, UnkSpitSegment_l484b10(start, end), &query)) {
            self->field_0x80 = query.hit.field_0x14;
            self->distance = Distance(self->start, self->field_0x80);
            self->field_0x8c = query.hit.field_0x2c;
            self->field_0x5c = 0.0f;
        }
    } else if (!fn_71008640a4(self->owner->field_0x2a0, g_unk_71726cf1e0)) {
        UnkSpitContainer_l484b10* container = reinterpret_cast<UnkSpitContainer_l484b10*>(self->owner->field_0x2a0);
        UnkSpitCollider_l484b10* collider = container->vf_0x168(*g_unk_71726cf1e0, *g_unk_71726cf1e0, CStrId(),
                                                              GameManagerIdTable().field_0x19d0, 0x100);
        if (collider) {
            COBox2D box = TurnedBox_l484b10(CVector2D{0.0f, 0.0f}, CVector2D{0.0f, 50.0f},
                                            atan2f(self->field_0x80.y - self->start.y,
                                                   self->field_0x80.x - self->start.x));
            SetBox_l484b10(AsBox_l484b10(collider->shape), box);
            UnkSpitShape_l484b10* shape = collider->shape;
            if (shape)
                shape = AsBox_l484b10(shape);
            Matrix44 inverse =
                fn_7100078314(&fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38)));
            Vector3 local = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&inverse),
                                                                        &self->start);
            shape->vf_0x70(&local);
            collider->vf_0x48();
            fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);
            self->field_0x58 = 0.0f;
            self->field_0x64 = 50000.0f;
        }
    }
}

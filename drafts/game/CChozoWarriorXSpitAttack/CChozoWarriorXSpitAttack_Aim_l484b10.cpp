// CChozoWarriorXSpitAttack's unit: aims the spit. On a new aim the start and direction are taken from the owner
// towards its target (or from the mouth, when the model has it) and cast through the collision tree, keeping the
// hit. Otherwise the spit's collider is created and turned along the aim.
// Inferred names, layouts and comments are unchecked unless marked.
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
// The name the spit's collider is registered under.
extern const CStrId g_unk_71726cf1e0[] __attribute__((visibility("hidden")));
// The name of the spit's origin in the model.
extern u64 g_unk_7101649880;

struct UnkSpitMovement_l484b10 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkSpitAttack_l484b10 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x38];
    bool aim;  // 0x48
    u8 pad_0x49[0xf];
    f32 field_0x58;
    f32 field_0x5c;
    f32 distance;    // 0x60
    f32 range;       // 0x64
    Vector3 dir;     // 0x68
    Vector3 start;   // 0x74
    Vector3 hit;     // 0x80
    Vector3 normal;  // 0x8c
};
static_assert(__builtin_offsetof(UnkSpitAttack_l484b10, normal) == 0x8c, "layout");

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
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkSpitHit_l484b10()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkSpitHit_l484b10) == 0x48, "UnkSpitHit_l484b10 layout");

// The cast's callback object: it keeps the closest hit.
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

// The collider's shape; kind 0x40 is an oriented box.
struct UnkSpitShape_l484b10 {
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
    virtual void SetPosition(const Vector3* position);
    virtual void vf_0x78();
    virtual void Refresh();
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
    virtual void Update();
    u8 pad_0x8[0x150];
    UnkSpitShape_l484b10* shape;  // 0x158
};

// The collision container's virtual call that builds a collider and registers it under `name`.
struct UnkSpitContainer_l484b10 {
    void** vtable;

    UnkSpitCollider_l484b10* Create(const CStrId& name, const CStrId& id, const CStrId& parent, const CStrId& layer,
                                    u32 kind) {
        using Fn = UnkSpitCollider_l484b10* (*)(UnkSpitContainer_l484b10*, const CStrId&, const CStrId&,
                                                const CStrId&, const CStrId&, u32, u32, u32, void*, s32, void*, s32,
                                                void*, s32, bool, bool, bool);
        return reinterpret_cast<Fn>(vtable[0x168 / 8])(this, name, id, parent, layer, kind, 0, 0, nullptr, -1,
                                                       nullptr, -1, nullptr, -1, false, false, true);
    }
};

static inline UnkSpitShape_l484b10* AsBox_l484b10(UnkSpitShape_l484b10* shape) {
    return shape->GetKind() == 0x40 ? shape : nullptr;
}

// The box of `size` around `center`, turned by `angle`.
static inline COBox2D TurnedBox_l484b10(const CVector2D& center, const CVector2D& size, f32 angle) {
    return COBox2D{center, {cosf(angle), sinf(angle)}, {-sinf(angle), cosf(angle)}, size, angle, 0.0f};
}

static inline void SetBox_l484b10(UnkSpitShape_l484b10* shape, const COBox2D& box) {
    shape->box = box;
    shape->Refresh();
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
    if (!self->aim) {
        if (fn_71008640a4(self->owner->field_0x2a0, g_unk_71726cf1e0))
            return;
        UnkSpitContainer_l484b10* container = reinterpret_cast<UnkSpitContainer_l484b10*>(self->owner->field_0x2a0);
        UnkSpitCollider_l484b10* collider = container->Create(*g_unk_71726cf1e0, *g_unk_71726cf1e0, CStrId(),
                                                              GameManagerIdTable().field_0x19d0, 0x100);
        if (!collider)
            return;
        COBox2D box = TurnedBox_l484b10(CVector2D{0.0f, 0.0f}, CVector2D{0.0f, 50.0f},
                                        atan2f(self->hit.y - self->start.y, self->hit.x - self->start.x));
        SetBox_l484b10(AsBox_l484b10(collider->shape), box);
        UnkSpitShape_l484b10* shape = collider->shape;
        if (shape)
            shape = AsBox_l484b10(shape);
        Matrix44 inverse =
            fn_7100078314(&fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38)));
        Vector3 local = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&inverse),
                                                                    &self->start);
        shape->SetPosition(&local);
        collider->Update();
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), true);
        self->field_0x58 = 0.0f;
        self->range = 50000.0f;
        return;
    }

    self->aim = false;
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
    if (target && tree) {
        self->start = Pos_l484b10(self->owner);
        self->dir = Normalized(Pos_l484b10(target) - self->start);
        Matrix44 mouth = Identity_l484b10();
        if (fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_7101649880, &mouth, 0)) {
            self->start = Vector3(mouth.m[3], mouth.m[7], mouth.m[11]);
            self->dir = Vector3(mouth.m[0], mouth.m[4], mouth.m[8]);
        }
    }

    u32 mask = static_cast<UnkSpitMovement_l484b10*>(self->owner->field_0x218)->mask;
    UnkSpitQuery_l484b10 query;
    CVector2D end = {self->dir.x * 5000.0f + self->start.x, self->dir.y * 5000.0f + self->start.y};
    CVector2D start = {self->start.x, self->start.y};
    if (Probe_l484b10(tree, mask, UnkSpitSegment_l484b10(start, end), &query)) {
        self->hit = query.hit.point;
        self->distance = Distance(self->start, self->hit);
        self->normal = query.hit.normal;
        self->field_0x5c = 0.0f;
    }
}

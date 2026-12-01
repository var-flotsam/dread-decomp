// CAutsharpAIComponent unit (tools/tu_map.py unit 572): handles a contact while the component waits (state 2):
// a polygon edge it can climb hands the contact to the owner's movement sink, a kind-4 shape turns it round
// (state 3); the base handler runs last. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/UnkMatrix44.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygonCollection2D;
struct UnkAutsharpAI_b0117;

UnkSegment2D fn_710012436c(const UnkPolygonCollection2D* self, u32 handle);
char* fn_71011065a8(char* p0, char* p1);
bool fn_71003cb4f8(UnkAutsharpAI_b0117* self);
void fn_71003cb864(UnkAutsharpAI_b0117* self);

struct UnkContact_l3cbed0;

// The owner's movement sink: vf_0x218 takes a contact.
struct UnkContactSink_l3cbed0 {
    void** vtable;

    void OnContact(UnkContact_l3cbed0* contact) {
        reinterpret_cast<void (*)(UnkContactSink_l3cbed0*, UnkContact_l3cbed0*)>(vtable[0x218 / 8])(this, contact);
    }
};

struct UnkAutsharpOwner_l3cbed0 {
    void** vtable;
    u8 pad_0x8[0x38 - 0x8];
    UnkXform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkContactSink_l3cbed0* sink;  // 0x218
    u8 pad_0x220[0x298 - 0x220];
    void* field_0x298;
    u8 pad_0x2a0[0x37c - 0x2a0];
    f32 radius;  // 0x37c
};
static_assert(__builtin_offsetof(UnkAutsharpOwner_l3cbed0, radius) == 0x37c, "owner layout");

struct UnkAutsharpAI_l3cbed0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkAutsharpOwner_l3cbed0* owner;  // 0x30
    u8 pad_0x38[0x146d8 - 0x38];
    s32 state;  // 0x146d8
    u8 pad_0x146dc[0x14748 - 0x146dc];
    bool has_target;      // 0x14748
    CVector2D target;     // 0x1474c
    u8 pad_0x14754[0x14780 - 0x14754];
    bool field_0x14780;
};
static_assert(__builtin_offsetof(UnkAutsharpAI_l3cbed0, field_0x14780) == 0x14780, "layout");

// The shape that was touched: vf_0x18 gives its kind; kind 0x10 holds polygons at +0xa8.
struct UnkContactShape_l3cbed0 {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 polygons[0x10];  // 0xa8

    s32 Kind() { return reinterpret_cast<s32 (*)(UnkContactShape_l3cbed0*)>(vtable[0x18 / 8])(this); }
};

struct UnkContactEntity_l3cbed0 {
    u8 pad_0x0[0x158];
    UnkContactShape_l3cbed0* shape;
};

struct UnkContactCollider_l3cbed0 {
    u8 pad_0x0[0x10];
    UnkContactEntity_l3cbed0* entity;
};

struct UnkContact_l3cbed0 {
    UnkContactCollider_l3cbed0* collider;
    u8 pad_0x8[8];
    u32 edge;          // 0x10
    CVector3D point;   // 0x14
};

// ---- the collision-tree segment query ----

struct UnkHitRef_l3cbed0 {
    base::UnkRefCounted* ptr;

    UnkHitRef_l3cbed0() : ptr(nullptr) {}
    ~UnkHitRef_l3cbed0() {
        if (base::UnkRefCounted* p = ptr) {
            if (--p->ref_count == 0)
                delete p;
        }
    }
};

struct UnkHitVec_l3cbed0 {
    f32 x, y, z;
    UnkHitVec_l3cbed0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l3cbed0 {
    UnkHitRef_l3cbed0 object;
    UnkHitRef_l3cbed0 field_0x8;
    s32 id;
    UnkHitVec_l3cbed0 point;
    UnkHitVec_l3cbed0 field_0x20;
    UnkHitVec_l3cbed0 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l3cbed0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkSegmentHitQuery_l3cbed0 {
    void** vtable;
    UnkCollisionHit_l3cbed0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l3cbed0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l3cbed0() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitSegment_l3cbed0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l3cbed0(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkTree;
struct UnkBox;

// ---- helpers ----

// The shape the contact touched when it is of `kind`, otherwise null.
static inline UnkContactShape_l3cbed0* ShapeOfKind(UnkContact_l3cbed0* contact, s32 kind) {
    UnkContactShape_l3cbed0* shape = contact->collider->entity->shape;
    return shape->Kind() == kind ? shape : nullptr;
}

static inline bool IsNear(f32 a, f32 b, f32 eps) {
    return a - eps <= b && a + eps >= b;
}

// Whether the contact point lies within 5 units of the target on both axes.
static inline bool IsAtTarget(UnkAutsharpAI_l3cbed0* self, UnkContact_l3cbed0* contact) {
    CVector2D pos;
    fn_710007b430(&pos, &contact->point);
    return IsNear(self->target.x, pos.x, 5.0f) && IsNear(self->target.y, pos.y, 5.0f);
}

// The owner's up axis (the matrix's second column).
static inline CVector3D UpAxis(UnkAutsharpOwner_l3cbed0* owner) {
    const UnkMatrix44& m = owner->xform.GetMatrix();
    CVector3D up = {m.m[1], m.m[5], m.m[9]};
    return up;
}

// Whether the edge's normal is (nearly) the owner's up axis or leans less than about 45 degrees from it.
static inline bool IsClimbable(UnkAutsharpAI_l3cbed0* self, const UnkSegment2D& edge) {
    UnkVec2Result n = fn_7100125e78(&edge);
    CVector3D normal = {n.x, n.y, 0.0f};
    CVector3D up = UpAxis(self->owner);
    f32 d = normal.x * up.x + normal.y * up.y + normal.z * up.z;
    return IsNear(d, 1.0f, 0.01f) || (d < 1.0f && d > 0.7f);
}

static inline void Climb(UnkAutsharpAI_l3cbed0* self, UnkContactSink_l3cbed0* sink, UnkContact_l3cbed0* contact) {
    sink->OnContact(contact);
    fn_71003cb864(reinterpret_cast<UnkAutsharpAI_b0117*>(self));
}

// The kind-5 block: all clear.
inline void SendKind5(UnkAutsharpAI_l3cbed0* self) {
    UnkParams params;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25b10 + 2;
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x34 = 5;
    fn_71006f4b0c(self->owner->field_0x298, &params, 0);
}

void fn_71003cbed0(UnkAutsharpAI_l3cbed0* self, UnkContact_l3cbed0* contact) {
    if (self->state == 2 && !self->field_0x14780) {
        UnkContactSink_l3cbed0* sink = self->owner->sink;
        if (UnkContactShape_l3cbed0* shape = ShapeOfKind(contact, 0x10)) {
            UnkSegment2D edge =
                fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(shape->polygons), contact->edge);
            if (self->has_target && !IsAtTarget(self, contact)) {
                if (IsClimbable(self, edge))
                    Climb(self, sink, contact);
                fn_71011065a8(reinterpret_cast<char*>(self), reinterpret_cast<char*>(contact));
                return;
            }
            if (!self->has_target) {
                UnkAutsharpOwner_l3cbed0* owner = self->owner;
                CVector2D start = {owner->xform.m[0][3], owner->xform.m[1][3]};
                CVector3D up = UpAxis(owner);
                f32 reach = self->owner->radius + 10.0f;
                CVector2D offset = {up.x * reach, up.y * reach};
                CVector2D end = start;
                end.x -= offset.x;
                end.y -= offset.y;
                UnkHitSegment_l3cbed0 segment(start, end);
                owner = self->owner;
                UnkSegmentHitQuery_l3cbed0 query(
                    CVector3D{owner->xform.m[0][3], owner->xform.m[1][3], owner->xform.m[2][3]});
                UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
                if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2) &&
                    IsClimbable(self, edge))
                    Climb(self, sink, contact);
            }
        } else if (ShapeOfKind(contact, 4) && fn_71003cb4f8(reinterpret_cast<UnkAutsharpAI_b0117*>(self))) {
            if (self->owner->sink)
                SendKind5(self);
            if (self->state != 3)
                self->state = 3;
        }
    }
    fn_71011065a8(reinterpret_cast<char*>(self), reinterpret_cast<char*>(contact));
}

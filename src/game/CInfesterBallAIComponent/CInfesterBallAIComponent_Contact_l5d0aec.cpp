// CInfesterBallAIComponent's unit (tools/tu_map.py unit 898): handles a contact. On an edge of a kind-0x10
// shape it reacts in one of three ways by the edge's normal, unless the point is where the last one of that way
// was; on a kind-4 shape by what fn_71005d13f8 says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CInfesterBallAIComponent.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkInfesterBallDeathAI_b60;
struct UnkInfesterBallAI_l5d13f8;
struct UnkInfesterBallAI_l5d1048;
struct UnkInfesterContact_l5d1048;
struct UnkInfesterBallAI_71005d11fc;
struct UnkInfesterBallArg_71005d11fc;
struct UnkInfesterBallAI_l5d0aec;

void fn_71005d0530(UnkInfesterBallDeathAI_b60* self);
bool fn_71005d13f8(UnkInfesterBallAI_l5d13f8* self, bool* flag);
void fn_71005d1048(UnkInfesterBallAI_l5d1048* self, UnkInfesterContact_l5d1048* contact);
void fn_71005d11fc(UnkInfesterBallAI_71005d11fc* self, UnkInfesterBallArg_71005d11fc* arg);
void fn_71005d16b8(UnkInfesterBallAI_l5d0aec* self);

struct UnkInfesterShape_l5d0aec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
};

// The shape of kind 0x10.
struct UnkInfesterPolygonShape_l5d0aec : UnkInfesterShape_l5d0aec {
    u8 pad_0x8[0xa0];
    u8 polygons[1];  // 0xa8: an UnkPolygonCollection2D
};

struct UnkInfesterCollider_l5d0aec {
    u8 pad_0x0[0x158];
    UnkInfesterShape_l5d0aec* shape;  // 0x158
};

struct UnkInfesterCollision_l5d0aec {
    u8 pad_0x0[0x10];
    UnkInfesterCollider_l5d0aec* collider;  // 0x10
};

struct UnkInfesterContact_l5d0aec {
    UnkInfesterCollision_l5d0aec* collision;
    u8 pad_0x8[0x8];
    u32 field_0x10;
    CVector3D field_0x14;
};

struct UnkInfesterOwner_l5d0aec {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkInfesterMover_l5d0aec {
    virtual void vf_0x0();
    u8 pad_0x8[0x1c08];
    bool field_0x1c10;

    void vf_0x218(UnkInfesterContact_l5d0aec* contact) {
        reinterpret_cast<void (*)(UnkInfesterMover_l5d0aec*, UnkInfesterContact_l5d0aec*)>(
            (*reinterpret_cast<void***>(this))[0x218 / 8])(this, contact);
    }
};

struct UnkInfesterTuning_l5d0aec {
    u8 pad_0x0[0x52c];
    s32 field_0x52c;
    s32 field_0x530;
};

// A remembered contact point.
struct UnkInfesterSpot_l5d0aec {
    bool set;
    CVector2D point;
};

struct UnkInfesterState_l5d0aec {
    UnkInfesterMover_l5d0aec* field_0x0;
    UnkInfesterTuning_l5d0aec* field_0x8;
    u8 pad_0x10[0x34];
    bool field_0x44;
    u8 pad_0x45[0x4];
    bool field_0x49;
    u8 pad_0x4a[0x1];
    bool field_0x4b;
    UnkInfesterSpot_l5d0aec field_0x4c;
    UnkInfesterSpot_l5d0aec field_0x58;
    UnkInfesterSpot_l5d0aec field_0x64;
    UnkInfesterSpot_l5d0aec field_0x70;
    u8 pad_0x7c[0x34];
    CVector2D field_0xb0;
    s32 field_0xb8;
    s32 field_0xbc;
};
static_assert(__builtin_offsetof(UnkInfesterState_l5d0aec, field_0x70) == 0x70, "layout");
static_assert(__builtin_offsetof(UnkInfesterState_l5d0aec, field_0xbc) == 0xbc, "layout");

struct UnkInfesterBallAI_l5d0aec {
    u8 pad_0x0[0x30];
    UnkInfesterOwner_l5d0aec* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkInfesterState_l5d0aec state;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5d0aec, state) == 0x146c8, "layout");

// A point projected onto the plane.
struct UnkInfesterPoint2D_l5d0aec : CVector2D {
    explicit UnkInfesterPoint2D_l5d0aec(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The contact's shape when it is of `kind`, otherwise null.
static inline UnkInfesterShape_l5d0aec* ShapeOfKind(const UnkInfesterContact_l5d0aec* contact, s32 kind) {
    UnkInfesterShape_l5d0aec* shape = contact->collision->collider->shape;
    return shape->vf_0x18() == kind ? shape : nullptr;
}

static inline bool IsEqual(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline bool IsAt(const UnkInfesterSpot_l5d0aec& spot, const CVector2D& point) {
    return IsEqual(spot.point.x, point.x, 5.0f) && IsEqual(spot.point.y, point.y, 5.0f);
}

static inline void SetPoint(CVector2D& out, const CVector2D& point) {
    out.x = point.x;
    out.y = point.y;
}

// A vector's part along the transform's second column.
static inline f32 UpDot(const CVector3D& v, const base::math::Matrix44& m) {
    return v.x * m.m[1] + v.y * m.m[5] + v.z * m.m[9];
}

static inline f32 Dot(const UnkVec2Result& a, const CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

// Whether the dot product is within 0.01 of 1, or between 0.7 and 1.
static inline bool IsMostlyUp(f32 up) {
    return IsEqual(up, 1.0f, 0.01f) || (up < 1.0f && up > 0.7f);
}

static inline s32 ReactA(UnkInfesterState_l5d0aec& state, UnkInfesterContact_l5d0aec* contact) {
    state.field_0x0->vf_0x218(contact);
    state.field_0x4b = true;
    ++state.field_0xb8;
    return 1;
}

static inline s32 ReactB(UnkInfesterBallAI_l5d0aec* self, UnkInfesterContact_l5d0aec* contact) {
    UnkInfesterState_l5d0aec& state = self->state;
    s32 reacted = 0;
    if (state.field_0xbc < state.field_0x8->field_0x530) {
        ++state.field_0xbc;
        fn_71005d1048(reinterpret_cast<UnkInfesterBallAI_l5d1048*>(self),
                      reinterpret_cast<UnkInfesterContact_l5d1048*>(contact));
        state.field_0x49 = true;
        reacted = 1;
    }
    ++state.field_0xb8;
    return reacted;
}

static inline s32 ReactC(UnkInfesterBallAI_l5d0aec* self, UnkInfesterContact_l5d0aec* contact, f32 side) {
    UnkInfesterState_l5d0aec& state = self->state;
    if (side < 0.0f)
        state.field_0x49 = true;
    fn_71005d11fc(reinterpret_cast<UnkInfesterBallAI_71005d11fc*>(self),
                  reinterpret_cast<UnkInfesterBallArg_71005d11fc*>(contact));
    ++state.field_0xb8;
    return 1;
}

static inline s32 HitEdge(UnkInfesterBallAI_l5d0aec* self, UnkInfesterContact_l5d0aec* contact,
                          UnkInfesterPolygonShape_l5d0aec* shape) {
    UnkInfesterState_l5d0aec& state = self->state;
    UnkSegment2D edge =
        fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(shape->polygons), contact->field_0x10);
    if ((fn_7100125e78(&edge).y > 0.0f || IsEqual(fn_7100125e78(&edge).y, 0.0f, 0.01f)) &&
        (!IsAt(state.field_0x58, UnkInfesterPoint2D_l5d0aec(contact->field_0x14)) || state.field_0x58.set)) {
        state.field_0x58.set = false;
        SetPoint(state.field_0x58.point, UnkInfesterPoint2D_l5d0aec(contact->field_0x14));

        f32 up;
        {
            UnkVec2Result n = fn_7100125e78(&edge);
            CVector3D normal = {n.x, n.y, 0.0f};
            up = UpDot(normal, fn_710002614c(&self->owner->transform));
        }
        f32 facing = Dot(fn_7100125e78(&edge), state.field_0xb0);
        f32 side = Dot(fn_7100125e78(&edge), state.field_0xb0);
        if (state.field_0x4c.set && !IsAt(state.field_0x4c, UnkInfesterPoint2D_l5d0aec(contact->field_0x14))) {
            if (IsMostlyUp(up))
                return ReactA(state, contact);
            if (IsEqual(facing, -1.0f, 0.01f)) {
                if (state.field_0x64.set && IsAt(state.field_0x64, UnkInfesterPoint2D_l5d0aec(contact->field_0x14)))
                    return 0;
                state.field_0x64.set = true;
                SetPoint(state.field_0x64.point, UnkInfesterPoint2D_l5d0aec(contact->field_0x14));
                return ReactB(self, contact);
            }
            if (state.field_0x70.set && IsAt(state.field_0x70, UnkInfesterPoint2D_l5d0aec(contact->field_0x14)))
                return 0;
            state.field_0x70.set = true;
            SetPoint(state.field_0x70.point, UnkInfesterPoint2D_l5d0aec(contact->field_0x14));
            return ReactC(self, contact, side);
        }
        if (state.field_0x44 || !state.field_0x4c.set) {
            if (IsMostlyUp(up))
                return ReactA(state, contact);
            if (IsEqual(facing, -1.0f, 0.01f)) {
                if (state.field_0x64.set && IsAt(state.field_0x64, UnkInfesterPoint2D_l5d0aec(contact->field_0x14)))
                    return 0;
                state.field_0x64.set = true;
                SetPoint(state.field_0x64.point, UnkInfesterPoint2D_l5d0aec(contact->field_0x14));
                return ReactB(self, contact);
            }
            if (state.field_0x70.set && IsAt(state.field_0x70, UnkInfesterPoint2D_l5d0aec(contact->field_0x14)))
                return 0;
            state.field_0x70.set = true;
            SetPoint(state.field_0x70.point, UnkInfesterPoint2D_l5d0aec(contact->field_0x14));
            return ReactC(self, contact, side);
        }
    }
    return 0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71005d0aec(UnkInfesterBallAI_l5d0aec* self, UnkInfesterContact_l5d0aec* contact) {
    UnkInfesterState_l5d0aec& state = self->state;
    bool reacted = false;
    if (UnkInfesterShape_l5d0aec* shape = ShapeOfKind(contact, 0x10)) {
        reacted = HitEdge(self, contact, static_cast<UnkInfesterPolygonShape_l5d0aec*>(shape)) != 0;
    } else if (ShapeOfKind(contact, 4)) {
        bool flag = true;
        if (fn_71005d13f8(reinterpret_cast<UnkInfesterBallAI_l5d13f8*>(self), &flag)) {
            if (flag)
                fn_71005cfa94(reinterpret_cast<UnkInfesterBallAI_l5cfa94*>(self), false);
            else
                fn_71005d0530(reinterpret_cast<UnkInfesterBallDeathAI_b60*>(self));
        } else {
            state.field_0x0->vf_0x218(contact);
            state.field_0x4b = true;
            ++state.field_0xb8;
            reacted = true;
        }
    }

    fn_71011065a8(reinterpret_cast<char*>(self), reinterpret_cast<char*>(contact));
    if (state.field_0x4c.set && !state.field_0x4b)
        state.field_0x0->field_0x1c10 = false;
    else if (state.field_0x4b)
        state.field_0x0->field_0x1c10 = true;
    if (state.field_0xb8 == state.field_0x8->field_0x52c)
        fn_71005cfa94(reinterpret_cast<UnkInfesterBallAI_l5cfa94*>(self), false);
    else if (reacted)
        fn_71005d16b8(self);
}

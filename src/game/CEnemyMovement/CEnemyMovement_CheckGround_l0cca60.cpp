// CEnemyMovement unit: looks for ground below the movement and starts the fall when there is none: at the ends of the
// link it is on while in state 4, else below the owner, where the navigation mesh has to agree.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIReach.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "game/UnkTU54.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassCanFallTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkGroundRef_l0cca60 {
    WeakHandle* ptr;

    UnkGroundRef_l0cca60() : ptr(nullptr) {}
    ~UnkGroundRef_l0cca60() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The collision hit fn_7100977e50 fills in (0x48 bytes).
struct UnkGroundHit_l0cca60 {
    UnkGroundRef_l0cca60 object;
    UnkGroundRef_l0cca60 field_0x8;
    s32 id;
    f32 values[12];

    UnkGroundHit_l0cca60() : id(-1), values() {}
};
static_assert(sizeof(UnkGroundHit_l0cca60) == 0x48, "layout");

// One end of a link: its point and the rotation of its surface.
struct UnkLinkEnd_l0cca60 {
    f32 x;
    f32 y;
    Vector3 angles;
};

// The link the movement takes (the 0x100-byte object of game/UnkObject_0x100.h).
struct UnkLink_l0cca60 {
    u8 pad_0x0[0x4];
    UnkLinkEnd_l0cca60 from;  // 0x4
    u8 pad_0x18[0x20 - 0x18];
    UnkLinkEnd_l0cca60 to;  // 0x20
    u8 pad_0x34[0x100 - 0x34];

    UnkLink_l0cca60() { fn_71002b57bc(Object()); }
    ~UnkLink_l0cca60() { fn_71002b6094(Object()); }
    UnkLink_l0cca60& operator=(const UnkLink_l0cca60& other) {
        fn_71002b5c90(Object(), other.Object());
        return *this;
    }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkLink_l0cca60) == 0x100, "layout");

struct UnkLinkState_l0cca60 {
    u8 pad_0x0[0xd0];
    UnkLink_l0cca60 link;  // 0xd0
    bool has_link;         // 0x1d0

    void GetLink(UnkLink_l0cca60& out) const {
        if (has_link)
            out = link;
    }
};

struct UnkGroundState_l0cca60 {
    void** vtable;
    u8 pad_0x8[8];
    s32 kind;  // 0x10

    Vector3 vf_0xb0() {
        return reinterpret_cast<Vector3 (*)(UnkGroundState_l0cca60*)>(vtable[0xb0 / 8])(this);
    }
};

struct UnkGroundTrack_l0cca60 {
    u8 pad_0x0[0x24];
    s32 length;  // 0x24
};

struct UnkGroundNavSource_l0cca60 {
    u8 pad_0x0[0x4f1];
    bool can_fall;  // 0x4f1
};

struct UnkGroundAI_l0cca60 {
    u8 pad_0x0[0x1610];
    UnkGroundNavSource_l0cca60* source;  // 0x1610
};

struct UnkGroundActor_l0cca60 {
    u8 pad_0x0[0x38];
    f32 transform[4][4];  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkGroundAI_l0cca60* ai;  // 0x240
    u8 pad_0x248[0x37c - 0x248];
    f32 height;  // 0x37c

    Vector3 Position() const { return Vector3(transform[0][3], transform[1][3], transform[2][3]); }
};

// The members of CEnemyMovement used here; the reflected class has only padding for them.
struct UnkGroundMovement_l0cca60 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkGroundActor_l0cca60* actor;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool falling;  // 0xf9
    u8 pad_0xfa[0x3d0 - 0xfa];
    u32 mask;  // 0x3d0
    u8 pad_0x3d4[0x848 - 0x3d4];
    UnkGroundState_l0cca60* state;  // 0x848
    u8 pad_0x850[0x17a0 - 0x850];
    UnkLinkState_l0cca60 link_state;  // 0x17a0

    void vf_0x218(UnkGroundHit_l0cca60* hit) {
        reinterpret_cast<void (*)(UnkGroundMovement_l0cca60*, UnkGroundHit_l0cca60*)>(vtable[0x218 / 8])(this, hit);
    }
    void vf_0x260() { reinterpret_cast<void (*)(UnkGroundMovement_l0cca60*)>(vtable[0x260 / 8])(this); }
    UnkCharacterMovement* vf_0x2a8() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkGroundMovement_l0cca60*)>(vtable[0x2a8 / 8])(this);
    }

    bool InState4() const { return state && state->kind == 4; }
    UnkLinkState_l0cca60* ActiveLinkState() { return InState4() ? &link_state : nullptr; }
    // The link state for a state known to be there.
    UnkLinkState_l0cca60* LinkStateFor(const UnkGroundState_l0cca60& current) {
        return current.kind == 4 ? &link_state : nullptr;
    }
    void SetFalling(bool value) {
        if (falling != value) {
            falling = value;
            vf_0x260();
        }
    }
};
static_assert(__builtin_offsetof(UnkGroundMovement_l0cca60, link_state) == 0x17a0, "layout");

struct UnkGroundPoint_l0cca60 {
    f32 x;
    f32 y;
    UnkGroundPoint_l0cca60(f32 x_, f32 y_) : x(x_), y(y_) {}
};

struct UnkGroundSegment_l0cca60 {
    UnkGroundPoint_l0cca60 start;
    UnkGroundPoint_l0cca60 end;
    UnkGroundPoint_l0cca60 delta;
    UnkGroundSegment_l0cca60(const UnkGroundPoint_l0cca60& s, const UnkGroundPoint_l0cca60& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// fn_7100ebfa7c's result: no cell (0xffff), no side (0xff), points cleared.
struct UnkGroundResult_l0cca60 {
    u16 cell;
    u8 side;
    UnkGroundPoint_l0cca60 points[5];
    f32 distance;
    UnkGroundResult_l0cca60()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// Probes from the owner's position, or from `from`, along `dir`.
static inline bool ProbeGround(UnkGroundMovement_l0cca60* self, const Vector3* dir, UnkGroundHit_l0cca60* hit,
                               f32 extra, const Vector3* from) {
    UnkCharacterMovement* character = self->vf_0x2a8();
    if (!character)
        return false;
    Vector3 pos = self->actor->Position();
    if (from)
        pos = *from;
    return fn_7100977e50(character, 1.0f, extra, 3.4028235e38f, 0.0f, self->mask,
                         reinterpret_cast<const CVector3D*>(&pos), nullptr, reinterpret_cast<UnkCollisionHit*>(hit),
                         reinterpret_cast<const CVector3D*>(dir));
}

static inline void SetIdentity(Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

// Turns the matrix by the angles.
static inline void Rotate(Matrix44& m, const Vector3& angles) {
    base::math::CopyMatrix(&m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), m));
}

// The matrix's second column: where it turns the y axis to.
static inline Vector3 Up(const Matrix44& m) {
    return Vector3(m.m[1], m.m[5], m.m[9]);
}

static inline Vector3 Opposite(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline Vector3 MovedAlong(const Vector3& point, const Vector3& dir, f32 distance) {
    return Vector3(point.x + distance * dir.x, point.y + distance * dir.y, point.z + distance * dir.z);
}

static const u64 kTrack = 0xf4061ff25a2163d6;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71010cca60(UnkGroundMovement_l0cca60* self) {
    UnkGroundHit_l0cca60 hit;
    Vector3 dir(0.0f, -1.0f, 0.0f);
    if (self->state)
        dir = self->state->vf_0xb0();

    if (self->InState4()) {
        UnkAnimationComponent* animation = self->actor->animation;
        auto* track =
            animation ? static_cast<UnkGroundTrack_l0cca60*>(fn_7101177d2c(animation, kTrack)) : nullptr;
        if (track) {
            u32 fall = 1;
            bool can_fall = fn_710117b348(animation, CCharClassCanFallTrack::refl_GetClass());
            f32 time = fn_7101177f58(self->actor->animation, kTrack);
            if (can_fall || time < track->length * 0.5f) {
                UnkLink_l0cca60 link;
                self->ActiveLinkState()->GetLink(link);
                const f32 height = self->actor->height;
                const Vector3 from_point(link.from.x, link.from.y, 0.0f);
                Matrix44 from_rotation;
                SetIdentity(from_rotation);
                Rotate(from_rotation, link.from.angles);
                const Vector3 from_up = Up(from_rotation);
                const Vector3 from_down = Opposite(from_up);
                const Vector3 from = MovedAlong(from_point, from_up, self->actor->height);
                if (ProbeGround(self, &from_down, &hit, height, &from)) {
                    const Vector3 to_point(link.to.x, link.to.y, 0.0f);
                    Matrix44 to_rotation;
                    SetIdentity(to_rotation);
                    Rotate(to_rotation, link.to.angles);
                    const Vector3 to_up = Up(to_rotation);
                    const Vector3 to_down = Opposite(to_up);
                    const Vector3 to = MovedAlong(to_point, to_up, self->actor->height);
                    fall = !ProbeGround(self, &to_down, &hit, height, &to);
                }
            } else {
                UnkLink_l0cca60 link;
                self->LinkStateFor(*self->state)->GetLink(link);
                const Vector3 to_point(link.to.x, link.to.y, 0.0f);
                Matrix44 to_rotation;
                SetIdentity(to_rotation);
                Rotate(to_rotation, link.to.angles);
                const Vector3 to_up = Up(to_rotation);
                const Vector3 to_down = Opposite(to_up);
                const f32 height = self->actor->height;
                const Vector3 to = MovedAlong(to_point, to_up, height);
                fall = !ProbeGround(self, &to_down, &hit, height, &to);
            }
            if (!fall)
                return;
        }
    } else if (ProbeGround(self, &dir, &hit, 10.0f, nullptr)) {
        UnkGroundAI_l0cca60* ai = self->actor->ai;
        UnkGroundNavSource_l0cca60* source = ai ? ai->source : nullptr;
        if (source) {
            UnkNavMeshManager* manager = NavMeshManager();
            UnkGroundResult_l0cca60 result;
            CVector2D start;
            {
                const Vector3 pos = self->actor->Position();
                fn_710007b430(&start, reinterpret_cast<const CVector3D*>(&pos));
            }
            CVector2D step;
            fn_710007b430(&step, reinterpret_cast<const CVector3D*>(&dir));
            const f32 length = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self)) + 10.0f;
            const CVector2D end = start + step * length;
            const UnkGroundSegment_l0cca60 segment(UnkGroundPoint_l0cca60(start.x, start.y),
                                                   UnkGroundPoint_l0cca60(end.x, end.y));
            const f32 half = fn_7100977b90(self).radius * 0.5f;
            if (fn_7100ebfa7c(manager, reinterpret_cast<const UnkSweep2D*>(&segment),
                              reinterpret_cast<Result*>(&result), half,
                              fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(source)), -1.0f)) {
                self->vf_0x218(&hit);
                return;
            }
        }
    }

    UnkGroundAI_l0cca60* ai = self->actor->ai;
    if (ai && ai->source && ai->source->can_fall) {
        {
            UnkGroundHit_l0cca60 none;
            fn_710097a664(reinterpret_cast<UnkMorphBall_l94b548*>(self),
                          reinterpret_cast<UnkProbeHit_l94b548*>(&none));
        }
        self->SetFalling(true);
        if (self->InState4())
            fn_7100974798(reinterpret_cast<UnkUnit1444_Event*>(&self->link_state), 1);
    }
}

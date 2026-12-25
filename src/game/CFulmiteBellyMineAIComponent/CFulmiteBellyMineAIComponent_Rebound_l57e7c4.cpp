// CFulmiteBellyMineAIComponent's unit: on a hit message, probes the segment below the actor; with ground
// there it hands the message to the owner, otherwise it launches back along the hit normal, flips its
// direction, tells the actor's +0x298 and sends an event for that side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CFulmiteBellyMineAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;


// A reference to a counted object (base::RefCounted), released when the count drops to zero.
struct UnkHitRefA_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefA_ovb0198u() : ptr(nullptr) {}
    UnkHitRefA_ovb0198u(const UnkHitRefA_ovb0198u& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkHitRefA_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRefA_ovb0198u& operator=(const UnkHitRefA_ovb0198u& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(base::RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};
struct UnkHitRefB_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefB_ovb0198u() : ptr(nullptr) {}
    UnkHitRefB_ovb0198u(const UnkHitRefB_ovb0198u& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkHitRefB_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRefB_ovb0198u& operator=(const UnkHitRefB_ovb0198u& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(base::RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};

// A vector copied component by component.
struct UnkHitVec_ovb0198u {
    f32 x, y, z;

    UnkHitVec_ovb0198u() {}
    UnkHitVec_ovb0198u(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_ovb0198u(const UnkHitVec_ovb0198u& o) : x(o.x), y(o.y), z(o.z) {}
    UnkHitVec_ovb0198u& operator=(const UnkHitVec_ovb0198u& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, the
// reversed normal and the normal, and flags.
struct UnkCollisionHit_ovb0198u {
    UnkHitRefA_ovb0198u object;
    UnkHitRefB_ovb0198u field_0x8;
    s32 id;
    UnkHitVec_ovb0198u point;
    UnkHitVec_ovb0198u field_0x20;
    UnkHitVec_ovb0198u normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_ovb0198u()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    // The hit as seen from the other side: the id kept only when flag 0 says it is set, the
    // second vector the reversed normal, flags 0x21 added.
    struct Reversed {};
    UnkCollisionHit_ovb0198u(const UnkCollisionHit_ovb0198u& o, Reversed)
        : object(o.object), field_0x8(o.field_0x8), id(o.flags & 1 ? o.id : -1), point(o.point), normal(o.normal),
          field_0x38(o.field_0x38), flags(o.flags | 0x21), field_0x40(o.field_0x40) {
        field_0x20 = UnkHitVec_ovb0198u(-normal.x, -normal.y, -normal.z);
    }
    UnkCollisionHit_ovb0198u& operator=(const UnkCollisionHit_ovb0198u& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkCollisionHit_ovb0198u) == 0x48, "UnkCollisionHit_ovb0198u layout");

// The segment query's callback object: the closest hit so far and the segment's origin. The
// vtables (reached through the GOT) are the callback's and its base's.
struct UnkSegmentHitQuery_ovb0198u {
    void** vtable;
    UnkCollisionHit_ovb0198u hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_ovb0198u(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_ovb0198u() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_ovb0198u {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_ovb0198u(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkBellyMineHit_l57e7c4;

struct UnkBellyMineOwner_l57e7c4 {
    void** vtable;
    u8 pad_0x8[0x1d0];
    CVector3D velocity;  // 0x1d8

    void vf_0x218(const UnkBellyMineHit_l57e7c4* hit) {
        reinterpret_cast<void (*)(UnkBellyMineOwner_l57e7c4*, const UnkBellyMineHit_l57e7c4*)>(
            vtable[0x218 / 8])(this, hit);
    }
};

struct UnkBellyMineTuning_l57e7c4 {
    u8 pad_0x0[0x53c];
    f32 scale_x;  // 0x53c
    f32 scale_y;  // 0x540
    u8 pad_0x544[0xc];
    f32 max_x;  // 0x550
    f32 max_y;  // 0x554
};

struct UnkBellyMineRebound_l57e7c4 {
    UnkBellyMineOwner_l57e7c4* owner;    // 0x0
    UnkBellyMineTuning_l57e7c4* tuning;  // 0x8
    u8 pad_0x10[0x23];
    bool handed_over;  // 0x33
    u8 pad_0x34[0x4];
    CVector3D push;  // 0x38
    bool push_set;   // 0x44
    u8 pad_0x45[0x3];
    CVector2D dir;  // 0x48
    u8 pad_0x50[0x10];
    bool launched;  // 0x60
    u8 pad_0x61[0x3];
    CVector2D origin;  // 0x64
};

struct UnkBellyMineAI_l57e7c4 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkBellyMineRebound_l57e7c4 rebound;  // 0x146c8
};

struct UnkBellyMineHit_l57e7c4 {
    u8 pad_0x0[0x14];
    CVector3D pos;     // 0x14
    CVector3D normal;  // 0x20
    f32 side;          // 0x2c
};

template <class T>
struct UnkOpt_l57e7c4 {
    T value;
    bool has;
};

// The facing query handed to the actor's +0x298 (vtable g_unk_7101a24b58).
struct UnkFaceQuery_l57e7c4 {
    void** vtable;
    UnkOpt_l57e7c4<CVector3D> dir;  // 0x8
    u8 pad_0x18[4];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
};
static_assert(sizeof(UnkFaceQuery_l57e7c4) == 0x38, "layout");

void fn_710057e7c4(UnkBellyMineAI_l57e7c4* self, const UnkBellyMineHit_l57e7c4* hit) {
    UnkBellyMineRebound_l57e7c4& rebound = self->rebound;
    UnkActor* actor = self->actor;
    f32 reach = actor->field_0x37c + 10.0f;
    CVector2D start = {actor->field_0x44, actor->field_0x54};
    UnkHitSegment_ovb0198u segment(start, CVector2D{reach * -0.0f + start.x, start.y - reach});
    UnkSegmentHitQuery_ovb0198u query(CVector3D{start.x, start.y, actor->field_0x64});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        rebound.owner->vf_0x218(hit);
        rebound.handed_over = true;
        return;
    }

    rebound.launched = true;
    {
        CVector2D origin;
        fn_710007b430(&origin, &hit->pos);
        rebound.origin.x = origin.x;
        rebound.origin.y = origin.y;
    }

    const CVector3D& velocity = rebound.owner->velocity;
    rebound.push.x = velocity.x;
    rebound.push.y = velocity.y;
    rebound.push.z = velocity.z;
    f32 z = rebound.push.z;
    f32 abs_x = fabsf(rebound.push.x);
    UnkBellyMineTuning_l57e7c4* tuning = rebound.tuning;
    f32 limit_x = abs_x > tuning->max_x ? tuning->max_x : abs_x;
    f32 abs_y = fabsf(rebound.push.y);
    f32 limit_y = abs_y > tuning->max_y ? tuning->max_y : abs_y;

    CVector3D normal = hit->normal;
    normal = base::math::Normalized(normal);
    CVector3D heading = rebound.push;
    heading = base::math::Normalized(heading);
    f32 side = base::math::Dot(CVector3D{-normal.y, normal.x, 0.0f}, heading);
    rebound.push = CVector3D{side - normal.x, side - normal.y, side - normal.z};

    rebound.push.x = rebound.push.x * (limit_x * fabsf(rebound.tuning->scale_x));
    rebound.push.y = rebound.push.y * (limit_y * fabsf(rebound.tuning->scale_y));
    rebound.push.z = z;

    rebound.dir.x = -rebound.dir.x;
    rebound.dir.y = -rebound.dir.y;

    UnkFaceQuery_l57e7c4 face;
    face.vtable = g_unk_7101a24b58 + 2;
    face.field_0x1c = false;
    face.field_0x20 = 0;
    face.field_0x28 = 0;
    face.field_0x30 = false;
    face.field_0x34 = 0;
    face.dir.value = {rebound.dir.x, rebound.dir.y, 0.0f};
    face.dir.has = true;
    fn_71006f4b0c(self->actor->field_0x298, &face, 1);

    rebound.push_set = true;
    u64 hash = hit->side > 0.0f ? 0xc34291fe505e9459ULL : 0x3244dfad058d513fULL;
    fn_710057ec5c(reinterpret_cast<UnkBellyMineAI_A3_b64*>(self), hash);
}

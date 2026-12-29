// build-flags: debug-info
// CChozoCommanderBeamBurstAttack unit: casts a segment 5000 long along the beam node's x axis, keeps the
// first hit (or clears the kept one on a miss) and places the beam effect at the node, turned towards the hit
// point or the segment's end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStaticZero_b152.h"
#include "game/UnkTU133.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

extern void* g_unk_7101a23e70[];

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l4294d8 {
    base::RefCounted* ptr;

    UnkHitRef_l4294d8() : ptr(nullptr) {}
    ~UnkHitRef_l4294d8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l4294d8& operator=(const UnkHitRef_l4294d8& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Reset() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            ptr = nullptr;
        }
    }
};

// A collision hit (0x48 bytes): the object hit, a second reference, an id, the point, two vectors, the
// fraction of the segment travelled and flags.
struct UnkHit_l4294d8 {
    UnkHitRef_l4294d8 object;
    UnkHitRef_l4294d8 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkHit_l4294d8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
    UnkHit_l4294d8& operator=(const UnkHit_l4294d8& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        fraction = o.fraction;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_l4294d8) == 0x48, "UnkHit_l4294d8 layout");

// The query's callback object for the first hit: the hit, the segment's origin (twice) and state words.
struct UnkFirstHitQuery_l4294d8 {
    void** vtable;
    UnkHit_l4294d8 hit;
    bool field_0x50;
    u32 field_0x54;
    Vector3 origin;
    u64 field_0x68;
    bool field_0x70;
    u32 field_0x74;
    Vector3 field_0x78;
    u64 field_0x88;

    explicit UnkFirstHitQuery_l4294d8(const Vector3& o) {
        vtable = g_unk_7101a23e70 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
        field_0x70 = false;
        field_0x78 = o;
        field_0x88 = 0;
    }
    ~UnkFirstHitQuery_l4294d8() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkFirstHitQuery_l4294d8) == 0x90, "UnkFirstHitQuery_l4294d8 layout");

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l4294d8 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l4294d8(const CVector2D& s, const CVector2D& e) : start(s), end(e), delta(e - s) {}
};

inline const UnkStaticZero_b152& StaticZero_l4294d8() {
    static UnkStaticZero_b152 s_value asm("g_unk_71726b5354");
    return s_value;
}

struct UnkBeamFx_l4294d8 {
    u8 pad_0x0[0x121];
    bool active;  // 0x121
};

struct UnkBeamOwner_l4294d8 {
    u8 pad_0x0[0x228];
    UnkEntity* entity;  // 0x228
};

struct UnkBeamAim_l4294d8 {
    u8 pad_0x0[0x8];
    UnkBeamOwner_l4294d8* owner;  // 0x8
    u8 pad_0x10[0x50];
    UnkBeamFx_l4294d8* fx;  // 0x60
};

void fn_71004294d8(UnkBeamAim_l4294d8* self, UnkHit_l4294d8* hit) {
    if (!self->fx || !self->fx->active)
        return;
    UnkEntity* entity = self->owner->entity;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);

    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    {
        u64 key = GameManagerIdTable().field_0xd58.data->Key();
        fn_71011735e8(entity, &key, &m, 0);
    }

    const Vector3 axis(m.m[0], m.m[4], 0.0f);
    const Vector3 origin(m.m[3], m.m[7], m.m[11]);
    Vector3 end = origin + Normalized(axis) * 5000.0f;

    UnkSegment_l4294d8 segment(CVector2D{origin.x, origin.y}, CVector2D{end.x, end.y});
    UnkFirstHitQuery_l4294d8 query(origin);
    if (fn_7100d5c518(tree, 0x80429, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        *hit = query.hit;
        end = hit->point;
    } else {
        hit->object.Reset();
        hit->field_0x8.Reset();
        hit->flags = StaticZero_l4294d8().value;
    }

    const Vector3 dir = Normalized(end - origin);
    fn_7100145f28(reinterpret_cast<UnkSwitchObject*>(self->fx), &origin);
    UnkSwitchObject* fx = reinterpret_cast<UnkSwitchObject*>(self->fx);
    const Vector3 angles(0.0f, 0.0f, atan2f(dir.y, dir.x) + 3.1415927f);
    fn_7100145f3c(fx, &angles);
}

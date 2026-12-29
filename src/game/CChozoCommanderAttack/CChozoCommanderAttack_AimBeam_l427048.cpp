// CChozoCommanderAttack's unit (tools/tu_map.py): aims the commander's beam. Casts a segment 5000 units along the
// facing of the beam's model node, in the plane, keeps what it hits (or nothing) in `hit`, and places the beam at
// the node, turned to the end point and stretched to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU133.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkBeamBurstUpdate_l428d50;
struct UnkBurstHit_l428d50;

// The vtable of the query that keeps the closest hit.
extern void* g_unk_7101a23e70[];

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkBeamRef_l427048 {
    base::RefCounted* ptr;

    UnkBeamRef_l427048() : ptr(nullptr) {}
    ~UnkBeamRef_l427048() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkBeamRef_l427048& operator=(const UnkBeamRef_l427048& other) {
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

// A zero whose constructor is not constexpr, so the static is guarded.
struct UnkStaticZero_l427048 {
    u32 value;
    UnkStaticZero_l427048() : value(0) {}
};

inline const UnkStaticZero_l427048& StaticZero_l427048() {
    static UnkStaticZero_l427048 s_value asm("g_unk_71726b5354");
    return s_value;
}

// A collision hit (0x48 bytes).
struct UnkBeamHit_l427048 {
    UnkBeamRef_l427048 object;
    UnkBeamRef_l427048 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkBeamHit_l427048()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
    UnkBeamHit_l427048& operator=(const UnkBeamHit_l427048& o) {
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
    // Empties the hit.
    void Reset() {
        object.Reset();
        field_0x8.Reset();
        flags = StaticZero_l427048().value;
    }
};
static_assert(sizeof(UnkBeamHit_l427048) == 0x48, "UnkBeamHit_l427048 layout");

// The query the cast fills: the closest hit to the origin.
struct UnkBeamQuery_l427048 {
    void** vtable;
    UnkBeamHit_l427048 hit;  // 0x8
    bool field_0x50;
    u8 pad_0x51[7];
    Vector3 origin;  // 0x58
    u64 field_0x68;
    bool field_0x70;
    u8 pad_0x71[7];
    Vector3 field_0x78;
    u64 field_0x88;

    explicit UnkBeamQuery_l427048(const Vector3& o)
        : vtable(g_unk_7101a23e70 + 2), field_0x50(false), origin(o), field_0x68(0), field_0x70(false),
          field_0x78(o), field_0x88(0) {}
    ~UnkBeamQuery_l427048() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkBeamQuery_l427048) == 0x90, "UnkBeamQuery_l427048 layout");

// A segment in the plane: its ends and the step from one to the other.
struct UnkBeamSegment_l427048 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkBeamSegment_l427048(const CVector2D& s, const CVector2D& e)
        : start(CVector2D{s.x, s.y}), end(e), delta(CVector2D{e.x - s.x, e.y - s.y}) {}
};

static inline CVector2D InPlane(const Vector3& v) {
    return CVector2D{v.x, v.y};
}

struct UnkBeam_l427048 {
    void** vtable;

    void SetScale(const Vector3& scale) {
        reinterpret_cast<void (*)(UnkBeam_l427048*, const Vector3*)>(vtable[0x20 / 8])(this, &scale);
    }
    void vf_0xe0(u32 slot, const void* value, bool flag) {
        reinterpret_cast<void (*)(UnkBeam_l427048*, u32, const void*, bool)>(vtable[0xe0 / 8])(this, slot, value,
                                                                                                flag);
    }

    void SetPosition(const Vector3& position) {
        fn_7100145f28(reinterpret_cast<UnkSwitchObject*>(this), &position);
    }
    void SetAngles(const Vector3& angles) {
        fn_7100145f3c(reinterpret_cast<UnkSwitchObject*>(this), &angles);
    }
};

struct UnkCommanderOwner_l427048 {
    u8 pad_0x0[0x228];
    UnkEntity* model;  // 0x228
};

struct UnkCommanderAttack_l427048 {
    u8 pad_0x0[0x8];
    UnkCommanderOwner_l427048* owner;  // 0x8
    u8 pad_0x10[0x38 - 0x10];
    bool firing;             // 0x38
    UnkBeam_l427048* beam;  // 0x40
};
static_assert(__builtin_offsetof(UnkCommanderAttack_l427048, beam) == 0x40, "layout");

// The transform of the model's node named by an id.
static inline bool FindNode(UnkEntity* model, const base::global::CStrId& name, base::math::Matrix44* out) {
    u64 key = name.data->Key();
    return fn_71011735e8(model, &key, out, 0);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100427048(UnkBeamBurstUpdate_l428d50* attack, f32 dt, f32 width, const void* first, const void* second,
                   UnkBurstHit_l428d50* burst_hit) {
    auto* self = reinterpret_cast<UnkCommanderAttack_l427048*>(attack);
    auto* hit = reinterpret_cast<UnkBeamHit_l427048*>(burst_hit);
    if (!self->firing)
        return;
    UnkEntity* model = self->owner->model;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    base::math::Matrix44 node = {};
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    FindNode(model, GameManagerIdTable().field_0xd58, &node);

    Vector3 position(node.m[3], node.m[7], node.m[11]);
    Vector3 direction = Normalized(Vector3(node.m[0], node.m[4], 0.0f));
    Vector3 start = position;
    Vector3 end = start + direction * 5000.0f;
    UnkBeamSegment_l427048 segment(InPlane(start), InPlane(end));
    UnkBeamQuery_l427048 query(start);
    if (fn_7100d5c518(tree, 0x80429, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        *hit = query.hit;
        end = hit->point;
    } else {
        hit->Reset();
    }

    f32 length = Distance(end, start);
    direction = Normalized(end - position);
    self->beam->SetPosition(position);
    self->beam->SetAngles(Vector3(0.0f, 0.0f, atan2f(direction.y, direction.x)));
    self->beam->SetScale(Vector3(length * 0.999f, width, width));
    self->beam->vf_0xe0(0, first, true);
    self->beam->vf_0xe0(2, second, true);
}

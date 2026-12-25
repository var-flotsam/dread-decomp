// CGooplotAIComponent (tools/tu_map.py unit 851): probes the collision tree straight down from the owner's
// position, 10 units past its radius at +0x37c, and gives the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l59aec4 {
    base::RefCounted* ptr;

    UnkHitRef_l59aec4() : ptr(nullptr) {}
    ~UnkHitRef_l59aec4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l59aec4& operator=(const UnkHitRef_l59aec4& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_l59aec4 {
    f32 x, y, z;

    UnkHitVec_l59aec4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l59aec4& operator=(const UnkHitVec_l59aec4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two
// vectors and flags.
struct UnkHit_l59aec4 {
    UnkHitRef_l59aec4 object;
    UnkHitRef_l59aec4 field_0x8;
    s32 id;
    UnkHitVec_l59aec4 point;
    UnkHitVec_l59aec4 field_0x20;
    UnkHitVec_l59aec4 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l59aec4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l59aec4& operator=(const UnkHit_l59aec4& o) {
        if (&o == this)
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
static_assert(sizeof(UnkHit_l59aec4) == 0x48, "UnkHit_l59aec4 layout");

// The segment query's callback object: the closest hit so far and the segment's origin. The
// vtables (reached through the GOT) are the callback's and its base's.
struct UnkSegmentQuery_l59aec4 {
    void** vtable;
    UnkHit_l59aec4 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l59aec4(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l59aec4() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l59aec4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l59aec4(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkGooplotCollision_l59aec4 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkGooplotOwner_l59aec4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkGooplotCollision_l59aec4* collision;  // 0x218
    u8 pad_0x220[0x37c - 0x220];
    f32 radius;  // 0x37c
};
static_assert(__builtin_offsetof(UnkGooplotOwner_l59aec4, radius) == 0x37c, "layout");

struct UnkGooplotAI_l59aec4 {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l59aec4* owner;  // 0x30
};

bool fn_710059aec4(UnkGooplotAI_l59aec4* self, UnkHit_l59aec4* out_hit) {
    UnkGooplotOwner_l59aec4* owner = self->owner;
    f32 length = owner->radius + 10.0f;
    const CVector2D up{0.0f, 0.9999f};
    const CVector2D down{-up.x, -up.y};
    const CVector2D step{length * down.x, length * down.y};
    base::math::Vector3 pos = owner->xform.GetTranslation();
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkSegment_l59aec4 segment(CVector2D{pos.x, pos.y}, CVector2D{pos.x + step.x, pos.y + step.y});
    u32 mask = owner->collision->mask;
    UnkSegmentQuery_l59aec4 query(CVector3D{pos.x, pos.y, pos.z});
    if (!fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return false;
    *out_hit = query.hit;
    return true;
}

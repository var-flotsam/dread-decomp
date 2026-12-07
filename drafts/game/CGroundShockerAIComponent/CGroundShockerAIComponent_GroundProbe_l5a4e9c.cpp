// CGroundShockerAIComponent's unit: casts a segment straight down from the owner's position plus an offset and,
// when it hits, returns the hit point and its distance from the start (-1 as the distance otherwise).
// Names and layouts are placeholders.
#include <math.h>
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A reference to a counted object, released when the count drops to zero.
struct UnkProbeRef_l5a4e9c {
    base::RefCounted* ptr;

    UnkProbeRef_l5a4e9c() : ptr(nullptr) {}
    ~UnkProbeRef_l5a4e9c() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkProbeVec_l5a4e9c {
    f32 x, y, z;

    UnkProbeVec_l5a4e9c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkProbeHit_l5a4e9c {
    UnkProbeRef_l5a4e9c object;
    UnkProbeRef_l5a4e9c field_0x8;
    s32 id;
    CVector3D point;
    UnkProbeVec_l5a4e9c field_0x20;
    UnkProbeVec_l5a4e9c normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkProbeHit_l5a4e9c()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkProbeHit_l5a4e9c) == 0x48, "UnkProbeHit_l5a4e9c layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkProbeQuery_l5a4e9c {
    void** vtable;
    UnkProbeHit_l5a4e9c hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkProbeQuery_l5a4e9c(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkProbeQuery_l5a4e9c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkProbeSegment_l5a4e9c {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkProbeSegment_l5a4e9c(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkProbeLayer_l5a4e9c {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkProbeOwner_l5a4e9c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkProbeLayer_l5a4e9c* layer;  // 0x218
    void* field_0x220;
};

struct UnkProbeSelf_l5a4e9c {
    u8 pad_0x0[0x30];
    UnkProbeOwner_l5a4e9c* owner;  // 0x30
};

bool fn_71005a4e9c(UnkProbeSelf_l5a4e9c* self, const CVector3D* offset, f32* distance, CVector3D* point) {
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
    if (!tree) {
        *distance = -1.0f;
        return false;
    }
    UnkProbeOwner_l5a4e9c* owner = self->owner;
    if (!owner->layer || !owner->field_0x220) {
        *distance = -1.0f;
        return false;
    }
    CVector3D start;
    start.x = owner->xform.m[0][3] + offset->x;
    start.y = owner->xform.m[1][3] + offset->y;
    start.z = owner->xform.m[2][3] + offset->z;
    CVector2D top;
    top.x = start.x;
    top.y = start.y;
    CVector2D bottom;
    bottom.x = start.x + 0.0f;
    bottom.y = start.y - 384.168f;
    UnkProbeSegment_l5a4e9c segment(top, bottom);
    UnkProbeQuery_l5a4e9c query(start);
    if (!fn_7100d5c518(tree, owner->layer->mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        *distance = -1.0f;
        return false;
    }
    *point = query.hit.point;
    f32 dx = query.hit.point.x - start.x;
    f32 dy = query.hit.point.y - start.y;
    f32 dz = query.hit.point.z - start.z;
    *distance = sqrtf(dx * dx + dy * dy + dz * dz);
    return true;
}

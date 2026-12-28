// CGroundShockerAIComponent's unit: casts a segment straight down from the owner's position plus an offset and,
// when it hits, gives the hit point and its distance from the start (-1 as the distance otherwise).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A counted reference, released when the count drops to zero.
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

// A collision hit (0x48 bytes).
struct UnkProbeHit_l5a4e9c {
    UnkProbeRef_l5a4e9c object;
    UnkProbeRef_l5a4e9c field_0x8;
    s32 id;
    CVector3D point;
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkProbeHit_l5a4e9c()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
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
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x218 - 0x68];
    UnkProbeLayer_l5a4e9c* layer;  // 0x218
    void* field_0x220;
};

struct UnkProbeSelf_l5a4e9c {
    u8 pad_0x0[0x30];
    UnkProbeOwner_l5a4e9c* owner;  // 0x30
};

bool fn_71005a4e9c(UnkProbeSelf_l5a4e9c* self, const CVector3D* offset, f32* distance, CVector3D* point) {
    using base::math::operator+;
    using base::math::operator-;
    UnkGameManager* gm = g_unk_7101d47310;
    if (gm->field_0x608 && gm->field_0x608->field_0x820 && self->owner->layer && self->owner->field_0x220) {
        UnkTree* tree = static_cast<UnkTree*>(gm->field_0x608->field_0x820);
        UnkProbeOwner_l5a4e9c* owner = self->owner;
        const CVector3D start = CVector3D{owner->x, owner->y, owner->z} + *offset;
        const u32 mask = owner->layer->mask;
        const CVector2D top{start.x, start.y};
        UnkProbeSegment_l5a4e9c segment(top, top + CVector2D{0.0f, -384.168f});
        UnkProbeQuery_l5a4e9c query(start);
        if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            point->x = query.hit.point.x;
            point->y = query.hit.point.y;
            point->z = query.hit.point.z;
            const CVector3D reach = query.hit.point - start;
            const f32 flat_sq = reach.x * reach.x + reach.y * reach.y;
            *distance = sqrtf(reach.z * reach.z + flat_sq);
            return true;
        }
    }
    *distance = -1.0f;
    return false;
}

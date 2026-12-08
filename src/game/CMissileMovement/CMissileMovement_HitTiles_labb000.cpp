// CMissileMovement's unit (tools/tu_map.py unit 1618): unless the missile hit a breakable tile group directly,
// queries the collision tree around the hit point (pulled back along the normal when bit 5 of the flags is set)
// and hands every breakable tile group found to the tile hit handler (fn_7100ac7db8). Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDroppableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern void* g_unk_7101a94fd8[];

struct UnkLavaDropsShape_A2_b71;
struct UnkGrappleBeamHit_ovb0047;
struct UnkGrappleHitData_ovb0047;
void fn_7100ac7db8(UnkGrappleBeamHit_ovb0047* self, ReflectedObject* tiles, void* a, void* b,
                   UnkGrappleHitData_ovb0047* hit);

struct UnkMissileVec_labb000 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkMissileHitLink_labb000 {
    u8 pad_0x0[0x10];
    ReflectedObject* object;  // 0x10
};

struct UnkMissileHitRef_labb000 : UnkRefObject {
    UnkMissileHitLink_labb000* link;  // 0x10
};

#pragma pack(push, 4)
struct UnkMissileHit_labb000 {
    UnkMissileHitRef_labb000* ref;
    UnkRefObject* second;
    u8 pad_0x10[4];
    UnkMissileVec_labb000 position;  // 0x14
    UnkMissileVec_labb000 normal;    // 0x20
    u8 pad_0x2c[0x10];
    u8 flags;  // 0x3c
    u8 pad_0x3d[0xb];

    // The object hit, when it is there.
    ReflectedObject* Object() const {
        if (!ref || !ref->link)
            return nullptr;
        return ref->link->object;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkMissileHit_labb000) == 0x48, "hit");
static_assert(__builtin_offsetof(UnkMissileHit_labb000, flags) == 0x3c, "hit");

static inline void ReleaseRef_labb000(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

static inline bool IsTileGroup_labb000(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100ca0484());
}

#pragma pack(push, 4)
// The hits of one query (vtable g_unk_7101a70eb0) and the position it was made at.
struct UnkMissileHitList_labb000 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkMissileHit_labb000)];  // 0xc
    UnkMissileVec_labb000 pos;                        // 0x90c

    UnkMissileHitList_labb000() : count(0) {}

    UnkMissileHit_labb000* items() { return reinterpret_cast<UnkMissileHit_labb000*>(storage); }

    ~UnkMissileHitList_labb000() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_labb000(items()[i].second);
            ReleaseRef_labb000(items()[i].ref);
        }
        count = 0;
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkMissileHitList_labb000, pos) == 0x90c, "list");

// The query's visitor (vtable g_unk_7101a94fd8).
struct UnkMissileHitVisitor_labb000 : UnkMissileHitList_labb000 {
    UnkMissileHitVisitor_labb000(UnkMissileVec_labb000 at) {
        vtable = g_unk_7101a94fd8 + 2;
        pos = at;
    }
};

void fn_7100abb000(void* self, void* a, void* b, UnkMissileHit_labb000* hit) {
    ReflectedObject* object = hit->Object();
    if (object && IsTileGroup_labb000(object))
        return;
    UnkMissileVec_labb000 at = {hit->position.x, hit->position.y, hit->position.z};
    if (hit->flags & 0x20) {
        f32 nx = hit->normal.x;
        f32 ny = hit->normal.y;
        f32 nz = hit->normal.z;
        at.x = at.x - nx * 25.0f;
        at.y = at.y - ny * 25.0f;
        at.z = at.z - nz * 25.0f;
    }
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return;
    UnkLavaDropsShape_A2_b71 shape(&at, 70.0f);
    UnkMissileHitVisitor_labb000 hits(at);
    if (QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x80000, reinterpret_cast<UnkShape*>(&shape),
                      reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), &hits, 0)) {
        for (UnkMissileHit_labb000* it = hits.items(); it != hits.items() + hits.count; ++it) {
            ReflectedObject* found = it->Object();
            if (found && IsTileGroup_labb000(found))
                fn_7100ac7db8(static_cast<UnkGrappleBeamHit_ovb0047*>(self), found, a, b,
                              reinterpret_cast<UnkGrappleHitData_ovb0047*>(it));
        }
    }
}

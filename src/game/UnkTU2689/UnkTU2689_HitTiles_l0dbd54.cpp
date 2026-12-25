// The player's movement (unit 2689, CPlayerMovement by its neighbours): goes through what a move touched, in
// order, and hits the breakable tiles the player's abilities can break (and the tiles the player's box covers at the
// new position), until something solid stands in the way of the move.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkHitFlags_b152.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkBreakableTile;
struct UnkTileGroupC;
struct UnkHitTileGroup;
struct UnkTileHitRecord;

struct UnkCounted_l0dbd54 {
    void** vtable;
    s32 count;
    ReflectedObject* object;  // 0x10

    void Destroy() { reinterpret_cast<void (*)(UnkCounted_l0dbd54*)>(vtable[2])(this); }
};

struct UnkCountedRef_l0dbd54 {
    UnkCounted_l0dbd54* ref;

    UnkCountedRef_l0dbd54() : ref(nullptr) {}
    ~UnkCountedRef_l0dbd54() {
        UnkCounted_l0dbd54* counted = ref;
        if (counted && --counted->count == 0)
            counted->Destroy();
    }
};

// The owner of a collider: what a hit's collider handle points at.
struct UnkCollider_l0dbd54 {
    u8 pad_0x0[0x10];
    ReflectedObject* owner;  // 0x10
};

// One contact of the move.
struct UnkHit_l0dbd54 {
    UnkCountedRef_l0dbd54 collider;
    UnkCountedRef_l0dbd54 field_0x8;
    s32 index;  // 0x10
    CVector3D point;       // 0x14
    CVector3D normal;      // 0x20
    CVector3D field_0x2c;  // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l0dbd54() : index(-1), point{}, normal{}, field_0x2c{}, field_0x38(0), flags(0), field_0x40(0) {}

    ReflectedObject* Owner() const { return reinterpret_cast<UnkCollider_l0dbd54*>(collider.ref->object)->owner; }
};
static_assert(sizeof(UnkHit_l0dbd54) == 0x48, "layout");
static_assert(__builtin_offsetof(UnkHit_l0dbd54, normal) == 0x20, "layout");

struct UnkTile_l0dbd54 {
    u32 id;
    u8 pad_0x4[0x34];
    s32 state;  // 0x38, 2 when broken
};

// A tile of the group and its contact (as UnkTileHitRecord).
struct UnkTileHit_l0dbd54 {
    UnkTile_l0dbd54* tile;
    UnkHit_l0dbd54 hit;
};
static_assert(sizeof(UnkTileHit_l0dbd54) == 0x50, "layout");

struct UnkHitList_l0dbd54 {
    const UnkHit_l0dbd54* data;
    u64 count;

    const UnkHit_l0dbd54* begin() const { return data; }
    const UnkHit_l0dbd54* end() const { return data + count; }
};

struct UnkActor_l0dbd54 {
    u8 pad_0x0[0x38];
    f32 transform[4][4];  // 0x38
    u8 pad_0x78[0x2e0 - 0x78];
    void* abilities;  // 0x2e0

    CVector3D Position() const { return CVector3D{transform[0][3], transform[1][3], transform[2][3]}; }
};

struct UnkPlayerMovement_l0dbd54 {
    u8 pad_0x0[0x30];
    UnkActor_l0dbd54* actor;  // 0x30
};

struct UnkBounds_l0dbd54 {
    CVector3D min;
    CVector3D max;
};

struct UnkShape_l0dbd54 {
    void** vtable;
    u8 local[8];

    UnkBounds_l0dbd54 Bounds() {
        return reinterpret_cast<UnkBounds_l0dbd54 (*)(UnkShape_l0dbd54*, const void*)>(vtable[0x28 / 8])(this, local);
    }
};

struct UnkMoverBody_l0dbd54 {
    u8 pad_0x0[0x158];
    UnkShape_l0dbd54* shape;  // 0x158
};

struct UnkMoveStep_l0dbd54 {
    u8 pad_0x0[0x8];
    UnkMoverBody_l0dbd54* body;  // 0x8
    u8 pad_0x10[0x28];
    CVector3D position;  // 0x38
};

void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);
void fn_7100ca35ec(UnkTileGroupC* self, u32 from, u32 kind, s32 a, s32 b);
char* fn_7100301f50(char* p0, char* p1, char* p2, u32 p3);
bool fn_7100ca2bac(UnkHitTileGroup* self, const CVector3D* from, const CVector3D* to, u32 max_hits,
                   UnkTileHitRecord* hits, u32* hit_count);
void fn_71010dd1d0(const UnkHit_l0dbd54** begin, const UnkHit_l0dbd54** end);

static inline bool FindTiles(ReflectedObject* group, const CVector3D& from, const CVector3D& to,
                             UnkTileHit_l0dbd54* hits, u32& hit_count) {
    return fn_7100ca2bac(reinterpret_cast<UnkHitTileGroup*>(group), &from, &to, 16,
                         reinterpret_cast<UnkTileHitRecord*>(hits), &hit_count);
}

static inline void HitTile(UnkQueryObj* tile, s32 kind, bool force) {
    fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(tile), kind, 0, false, force);
}

static inline bool IsNear(f32 value, f32 to, f32 tolerance) {
    return value - tolerance <= to && value + tolerance >= to;
}

static inline bool IsZero(const CVector3D& v) {
    return IsNear(v.x, 0.0f, 0.001f) && IsNear(v.y, 0.0f, 0.001f) && IsNear(v.z, 0.0f, 0.001f);
}

void fn_71010dbd54(UnkPlayerMovement_l0dbd54* self, const UnkHitList_l0dbd54* contacts, void*,
                   UnkMoveStep_l0dbd54* step) {
    const u32 contact_count = contacts->count;
    CRntVector<const UnkHit_l0dbd54*> hits(5, 0);
    hits.Reserve(contact_count);
    for (const UnkHit_l0dbd54& contact : *contacts)
        hits.PushBack(&contact);
    fn_71010dd1d0(hits.begin(), hits.end());

    for (const UnkHit_l0dbd54*& hit : hits) {
        ReflectedObject* group = hit->Owner();
        if (group && fn_710009d50c(group->refl_GetDynamicClass(), fn_7100ca0484())) {
            UnkQueryObj* tile = fn_7100ca2048(group, const_cast<CVector3D*>(&hit->point), 1);
            if (!tile)
                continue;
            const UnkHitFlags_b152 flags =
                fn_7100301c0c(self->actor->abilities, tile, const_cast<UnkHit_l0dbd54*>(hit));
            if (!(flags.bits & 1))
                continue;
            const bool stops = (flags.bits & 4) != 0;
            HitTile(tile, stops, false);
            if (fn_7100c9e960(tile) == 9)
                fn_7100ca35ec(reinterpret_cast<UnkTileGroupC*>(group), reinterpret_cast<UnkTile_l0dbd54*>(tile)->id, 9,
                              stops, 0);
            if (!stops) {
                const UnkBounds_l0dbd54 bounds = step->body->shape->Bounds();
                UnkTileHit_l0dbd54 tiles[16];
                u32 tile_count = 0;
                if (FindTiles(group, step->position + bounds.min, step->position + bounds.max, tiles, tile_count) &&
                    tile_count != 0) {
                    for (u64 i = 0; i < tile_count; ++i) {
                        UnkTileHit_l0dbd54& other = tiles[i];
                        if (other.tile->state == 2)
                            continue;
                        const u32 more = fn_7100301c0c(self->actor->abilities, other.tile, &other.hit).bits;
                        if (more & 1)
                            HitTile(reinterpret_cast<UnkQueryObj*>(other.tile), 0, true);
                    }
                }
            }
            fn_7100301f50(static_cast<char*>(self->actor->abilities), reinterpret_cast<char*>(tile),
                          reinterpret_cast<char*>(group), stops);
        } else {
            const CVector3D move = step->position - self->actor->Position();
            if (IsZero(move))
                break;
            const CVector3D direction = Normalized(move);
            if (IsZero(direction))
                break;
            if (fabsf(Dot(direction, hit->normal)) >= 0.97f)
                break;
        }
    }
    hits.Free();
}

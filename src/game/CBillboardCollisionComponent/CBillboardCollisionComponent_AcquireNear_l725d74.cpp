// CBillboardCollisionComponent's unit (tools/tu_map.py): gives a collider to one billboard near a point. The groups
// come nearest first: in one that has no collider yet, a random free billboard takes it; failing that, in a wide
// group that has one, a random free billboard near the one that holds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdlib>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU67.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;

struct UnkBillboardComponent_l7294d4;
struct UnkPoint_l7294d4;
struct UnkObj_710072a110;
// Collects the shown groups, nearest to the point first.
void fn_71007294d4(UnkBillboardComponent_l7294d4* self, const UnkPoint_l7294d4* point,
                   CRntVector<UnkObj_710072a110*>* out);

struct UnkBillboardEntry_l72612c;
struct UnkBillboardCollision_l72612c;
struct UnkBillboardKey_l72612c;
// Takes a free collider for the billboard and places it there.
UnkBillboardEntry_l72612c* fn_710072612c(UnkBillboardCollision_l72612c* self, UnkBillboardKey_l72612c* key);

struct UnkBillboardCollision_l725d74;
struct UnkGroup_l725d74;
struct UnkWeakTarget;

struct UnkBillboard_l725d74 {
    u8 pad_0x0[0x10];
    UnkGroup_l725d74* group;  // 0x10
    u8 pad_0x18[0xd];
    bool field_0x25;
};

struct UnkGroup_l725d74 {
    u8 pad_0x0[0x20];
    u32 id;  // 0x20
    u8 pad_0x24[0x1c];
    f32 radius;  // 0x40
    u8 pad_0x44[0x74];
    CRntVector<UnkBillboard_l725d74*> billboards;  // 0xb8

    // Billboard i, or null past the end.
    UnkBillboard_l725d74* Get(u32 i) { return i < billboards.count ? billboards.data[i] : nullptr; }
};
static_assert(__builtin_offsetof(UnkGroup_l725d74, billboards) == 0xb8, "UnkGroup_l725d74 layout");

// The owner's AI, asked whether a group may collide (slot 58).
struct UnkOwnerAI_l725d74 {
    typedef bool (*CanCollideFn)(UnkOwnerAI_l725d74*, UnkGroup_l725d74*);
    struct VTable {
        u8 pad_0x0[0x1d0];
        CanCollideFn can_collide;  // 0x1d0
    };
    const VTable* vtable;

    bool CanCollide(UnkGroup_l725d74* group) { return vtable->can_collide(this, group); }
};

template <class T>
struct UnkLink_l725d74 {
    u8 pad_0x0[0x10];
    T* object;  // 0x10
};

// The colliders by billboard: values and keys side by side.
struct UnkColliderMap_l725d74 {
    void** values;
    UnkBillboard_l725d74** keys;
    u32 count;

    void** Find(const UnkBillboard_l725d74* key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
    bool Has(const UnkBillboard_l725d74* key) { return Find(key) != &values[count]; }

    // The billboard of the group that holds a collider, or null.
    UnkBillboard_l725d74* FindInGroup(const UnkGroup_l725d74* group) {
        for (UnkBillboard_l725d74 **it = keys, **end = keys + count; it != end; ++it) {
            if ((*it)->group->id == group->id)
                return *it;
        }
        return nullptr;
    }
};

struct UnkCollision_l725d74 {
    u8 pad_0x0[0x130];
    UnkLink_l725d74<UnkBillboardComponent_l7294d4>* billboards;  // 0x130
    UnkLink_l725d74<UnkOwnerAI_l725d74>* ai;                     // 0x138
    UnkColliderMap_l725d74 colliders;                            // 0x140
    u8 pad_0x158[0x190 - 0x158];
    CRntVector<u32> counters;  // 0x190: the colliders of each group
};
static_assert(__builtin_offsetof(UnkCollision_l725d74, counters) == 0x190, "UnkCollision_l725d74 layout");

// The groups near the point: a vector that frees its array.
struct UnkGroupList_l725d74 : CRntVector<UnkGroup_l725d74*> {
    UnkGroupList_l725d74() : CRntVector(0xf) {}
    ~UnkGroupList_l725d74() { Free(); }
};

static inline u32 RandomIndex(u32 count) {
    return count ? (rand() & 0x7fff) % count : 0;
}

static inline bool IsInUse(UnkBillboard_l725d74* billboard) {
    return fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(billboard));
}

static inline bool IsFree(UnkBillboard_l725d74* billboard) {
    return IsInUse(billboard) && billboard->field_0x25;
}

static inline UnkVec3Result Position(UnkBillboard_l725d74* billboard) {
    return GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(billboard));
}

static inline f32 DistanceSq(const UnkVec3Result& a, const UnkVec3Result& b) {
    return DistanceSq(reinterpret_cast<const CVector3D&>(a), reinterpret_cast<const CVector3D&>(b));
}

static inline UnkWeakTarget* Acquire(UnkCollision_l725d74* self, UnkBillboard_l725d74* billboard) {
    return reinterpret_cast<UnkWeakTarget*>(fn_710072612c(reinterpret_cast<UnkBillboardCollision_l72612c*>(self),
                                                          reinterpret_cast<UnkBillboardKey_l72612c*>(billboard)));
}

UnkWeakTarget* fn_7100725d74(UnkBillboardCollision_l725d74* component, const CVector3D* pos) {
    auto* self = reinterpret_cast<UnkCollision_l725d74*>(component);
    UnkGroupList_l725d74 groups;
    fn_71007294d4(self->billboards ? self->billboards->object : nullptr,
                  reinterpret_cast<const UnkPoint_l7294d4*>(pos),
                  reinterpret_cast<CRntVector<UnkObj_710072a110*>*>(&groups));
    for (UnkGroup_l725d74* group : groups) {
        if (!self->ai->object->CanCollide(group))
            continue;
        if (*fn_710008c504(&self->counters, group->id) != 0)
            continue;
        u32 count = group->billboards.count;
        u32 start = RandomIndex(count);
        for (u32 i = 0; i < count; ++i) {
            UnkBillboard_l725d74* billboard = group->Get((i + start) % count);
            if (billboard && IsInUse(billboard) && !self->colliders.Has(billboard) && IsFree(billboard))
                return Acquire(self, billboard);
        }
    }
    for (UnkGroup_l725d74* group : groups) {
        if (!self->ai->object->CanCollide(group))
            continue;
        f32 radius = group->radius;
        u32 held = *fn_710008c504(&self->counters, group->id);
        if (!(radius > 150.0f && held == 1))
            continue;
        u32 count = group->billboards.count;
        u32 start = RandomIndex(count);
        UnkBillboard_l725d74* holder = self->colliders.FindInGroup(group);
        for (u32 i = 0; i < count; ++i) {
            UnkBillboard_l725d74* billboard = group->Get((start + i) % count);
            if (billboard == holder)
                continue;
            UnkVec3Result from = Position(holder);
            UnkVec3Result to = Position(billboard);
            if (billboard && DistanceSq(from, to) < radius * radius * 0.25f && IsFree(billboard))
                return Acquire(self, billboard);
        }
    }
    return nullptr;
}

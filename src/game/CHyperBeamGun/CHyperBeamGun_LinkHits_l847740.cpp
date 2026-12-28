// CHyperBeamGun's unit (tools/tu_map.py unit 1305): collects what a shape overlaps, drops the pairs of hits that
// lie on each other, and links each hit left to the nearest one after it, adding the path between the two to
// one list. The list is not used here.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CDroppableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkHyperBeamGunHits_ovb0127;

// An entry of 0x14 bytes whose last word (a float) starts at -1 whenever it is made or copied.
struct UnkHyperBeamEntry_ovb0127 {
    u32 values[4];
    f32 field_0x10;
    UnkHyperBeamEntry_ovb0127() : values{0, 0, 0, 0}, field_0x10(-1.0f) {}
    UnkHyperBeamEntry_ovb0127(const UnkHyperBeamEntry_ovb0127& o) {
        for (int i = 0; i < 4; ++i)
            values[i] = o.values[i];
        field_0x10 = -1.0f;
    }
};

using UnkHyperBeamEntries_ovb0127 = base::global::CRntVector<UnkHyperBeamEntry_ovb0127>;

UnkHyperBeamEntries_ovb0127* fn_710084888c(UnkHyperBeamEntries_ovb0127* self,
                                           const UnkHyperBeamEntries_ovb0127* other);
UnkHyperBeamEntry_ovb0127* fn_7100848ab8(UnkHyperBeamEntries_ovb0127* self, u32 index);

// The same entry by what it is: a leg of the beam's path, whose length is measured later (-1 until then).
struct UnkBeamLeg_l847740 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkBeamLeg_l847740(const UnkBeamLeg_l847740& other) {
        start.x = other.start.x;
        start.y = other.start.y;
        end.x = other.end.x;
        end.y = other.end.y;
        length = -1.0f;
    }
};
static_assert(sizeof(UnkBeamLeg_l847740) == sizeof(UnkHyperBeamEntry_ovb0127), "layout");

struct UnkBeamHitRef_l847740 {
    UnkRefObject* ptr;

    ~UnkBeamHitRef_l847740() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// A hit of a collision query.
#pragma pack(push, 4)
struct UnkBeamHit_l847740 {
    UnkBeamHitRef_l847740 field_0x0;
    UnkBeamHitRef_l847740 field_0x8;
    s32 id;
    Vector3 point;  // 0x14
    u8 pad_0x20[0x28];
};

// The hits of one query (vtable g_unk_7101a70eb0).
struct UnkBeamHits_l847740 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkBeamHit_l847740)];  // 0xc

    UnkBeamHit_l847740* items() { return reinterpret_cast<UnkBeamHit_l847740*>(storage); }

    UnkBeamHits_l847740() {
        vtable = g_unk_7101a70eb0 + 2;
        count = 0;
    }
    ~UnkBeamHits_l847740() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u64 i = 0; i < count; i++)
            items()[i].~UnkBeamHit_l847740();
        count = 0;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkBeamHit_l847740) == 0x48, "layout");

// The length of the path from one hit to another over the shape, and the path.
f32 fn_7100848390(UnkShape* shape, const UnkBeamHit_l847740* from, const UnkBeamHit_l847740* to,
                  UnkHyperBeamEntries_ovb0127* path);

// A list freed at the end of its scope.
template <class T>
struct UnkTempList_l847740 : base::global::CRntVector<T> {
    UnkTempList_l847740() : base::global::CRntVector<T>(0xf) {}
    ~UnkTempList_l847740() { this->Free(); }

    // Appends a copy; growing copies the elements over one by one.
    inline void Add(const T& value) {
        u32 n = this->count;
        const u32 old_capacity = this->capacity;
        const u32 new_capacity = old_capacity <= n ? this->GrownCapacity(n) : old_capacity;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        T* p;
        if (old_capacity < new_capacity) {
            p = static_cast<T*>(this->allocator->Allocate((u64)new_capacity * sizeof(T), 8, this->flags));
            if (this->data) {
                T* src = this->data;
                T* dst = p;
                for (u32 i = 0; i < this->count; ++i, ++dst, ++src)
                    new (dst) T(*src);
                this->allocator->Free(this->data);
            }
            n = this->count;
            this->data = p;
            this->capacity = new_capacity;
        } else {
            p = this->data;
        }
        new (&p[n]) T(value);
        ++this->count;
    }
};

static inline f32 LengthSq_l847740(const Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

void fn_7100847740(UnkHyperBeamGunHits_ovb0127* /*self*/, UnkShape* shape) {
    if (!shape)
        return;
    UnkBeamHits_l847740 hits;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x401, shape,
                                                       reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), &hits, 0))
        return;

    const u32 hit_count = hits.count;
    UnkTempList_l847740<u32> left;
    left.Reserve(hit_count);
    for (u32 i = 0; i < hit_count; ++i)
        left.PushBackCopy(i);

    // Two hits on the same spot cancel each other.
    for (u32 i = 0; i < left.count - 1; ++i) {
        const UnkBeamHit_l847740& hit = hits.items()[left.GrowAt(i)];
        for (u32 j = i + 1; j < left.count; ++j) {
            const UnkBeamHit_l847740& other = hits.items()[left.GrowAt(j)];
            if (LengthSq_l847740(hit.point - other.point) <= 0.1f) {
                left.EraseAt(j);
                left.EraseAt(i--);
                break;
            }
        }
    }

    UnkTempList_l847740<UnkBeamLeg_l847740> legs;
    for (u32 i = 0; i < left.count - 1; ++i) {
        UnkTempList_l847740<UnkHyperBeamEntry_ovb0127> nearest_path;
        const UnkBeamHit_l847740& hit = hits.items()[left.GrowAt(i)];
        f32 nearest_distance = 3.40282347e+38f;
        s32 nearest = -1;
        for (u32 j = i + 1; j < left.count; ++j) {
            const UnkBeamHit_l847740& other = hits.items()[left.GrowAt(j)];
            UnkTempList_l847740<UnkHyperBeamEntry_ovb0127> path;
            const f32 distance = fn_7100848390(shape, &hit, &other, &path);
            if (distance > 0.0f && distance < nearest_distance) {
                fn_710084888c(&nearest_path, &path);
                nearest_distance = distance;
                nearest = j;
            }
        }
        if (nearest != -1) {
            // Reached through the growing accessor first; its value isn't used.
            left.GrowAt(nearest);
            left.EraseAt(nearest);
            left.EraseAt(i--);
            for (u32 k = 0; k < nearest_path.count; ++k)
                legs.Add(*reinterpret_cast<const UnkBeamLeg_l847740*>(fn_7100848ab8(&nearest_path, k)));
        }
    }
}

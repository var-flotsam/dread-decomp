// CCollisionComponent unit: tests a shape placed by a transform against the component's records whose
// collider bounds overlap the shape's, until the query says stop; returns whether anything was hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkTU365.h"
#include "game/UnkVisitResult_b0040.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The shared empty result, set up on first use.
static inline const UnkVisitResult_b0040& NoResult() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4780), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4780)) {
            g_unk_71726a4778.value = 0;
            __cxa_guard_release(&g_unk_71726a4780);
        }
    }
    return g_unk_71726a4778;
}

struct UnkCollisionOverlapQuery_ovb0107;
struct UnkCollisionShapeNode_ovb0107;
bool fn_7100865010(UnkCollisionOverlapQuery_ovb0107* self, UnkCollisionShapeNode_ovb0107* node);

// The query fn_7100865010 reads, with the shape's placement as a matrix.
struct UnkOverlapQuery_l864e34 {
    u32 mask;                     // 0x0
    void* filter;                 // 0x8
    UnkVisitResult_b0040 result;  // 0x10
    UnkShape* shape;              // 0x18
    UnkMtx44 transform;           // 0x20
    u16 flags;                    // 0x60
};

struct UnkCollisionRecord_l864e34 {
    u8 pad_0x0[0x28];
    UnkBvhCollider* object;  // 0x28
};
static_assert(sizeof(UnkCollisionRecord_l864e34) == 0x30, "record size");

struct UnkCollisionContainer_l864e34 {
    u8 pad_0x0[0x48];
    UnkCollisionRecord_l864e34* records;  // 0x48
    u32 recordCount;                      // 0x50

    struct Iterator {
        UnkCollisionRecord_l864e34* at;
        UnkCollisionRecord_l864e34& operator*() const { return *at; }
        Iterator& operator++() {
            ++at;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return at != other.at; }
    };
    Iterator begin() const { return {records}; }
    Iterator end() const { return {records + recordCount}; }
};

// The collider's bounds, refreshed first when they are out of date.
static inline const UnkBox& Bounds(UnkBvhCollider* collider) {
    if (collider->boundsDirty)
        collider->UpdateBounds();
    return collider->bounds;
}

// Whether two boxes overlap.
static inline bool Overlaps(const UnkBox& a, const UnkBox& b) {
    if (!(a.max.x >= b.min.x))
        return false;
    const f32 left = a.min.x;
    const f32 top = a.max.y;
    const f32 low = a.min.y;
    const f32 right = b.max.x;
    const f32 bottom = b.min.y;
    const f32 high = b.max.y;
    return (left <= right) & ((top >= bottom) & (low <= high));
}

bool fn_7100864e34(UnkCollisionContainer_l864e34* self, u32 mask, UnkShape* shape, const UnkMtx44* xf, void* filter,
                   u32 flags) {
    base::math::Matrix44 m = fn_71000127c8(reinterpret_cast<const base::math::Matrix44&>(*xf),
                                             reinterpret_cast<const base::math::Matrix44&>(shape->transform));
    UnkBox bounds = shape->vf_0x28(reinterpret_cast<const UnkMtx44&>(m));
    UnkOverlapQuery_l864e34 query = {mask, filter, NoResult(),
                                     shape, reinterpret_cast<const UnkMtx44&>(m), static_cast<u16>(flags)};
    for (UnkCollisionRecord_l864e34& record : *self) {
        if (Overlaps(Bounds(record.object), bounds)) {
            if (!fn_7100865010(reinterpret_cast<UnkCollisionOverlapQuery_ovb0107*>(&query),
                               reinterpret_cast<UnkCollisionShapeNode_ovb0107*>(record.object)))
                break;
        }
    }
    return query.result.value & 1;
}

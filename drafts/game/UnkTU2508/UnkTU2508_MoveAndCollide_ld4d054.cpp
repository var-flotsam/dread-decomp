// Unit 2508: moves a mover's shape by one step's delta: sweeps the shape through the mover's collision trees, takes
// the nearest hit, moves up to it and has the hit resolved (one hit at a time or all of them, by the mover's mode).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkStaticZero_b152.h"
#include "game/UnkTU54.h"
#include "game/UnkUnusedArg_b49.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Matrix44;
using base::math::Vector3;

extern void* g_unk_7101a862b8[];
extern const Vector3 g_unk_710164baa4 __attribute__((visibility("hidden")));  // one, as a scale

// A collision hit, as UnkHit_ld5b268, with the fraction of the sweep it is at.
struct UnkHit_ld4d054 {
    UnkHitRef_ld5b268 object;
    UnkHitRef_ld5b268 field_0x8;
    s32 id;
    UnkHitVec_ld5b268 point;       // 0x14
    UnkHitVec_ld5b268 field_0x20;  // a normal
    UnkHitVec_ld5b268 normal;      // 0x2c
    f32 fraction;                  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkHit_ld4d054& operator=(const UnkHit_ld4d054& o) {
        if (&o == this)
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
static_assert(sizeof(UnkHit_ld4d054) == 0x48, "UnkHit_ld4d054 layout");

#pragma pack(push, 4)
// Up to 16 hits, constructed as they are added.
struct UnkHitArray_ld4d054 {
    u32 count;
    u8 storage[16 * sizeof(UnkHit_ld4d054)];  // 0x4

    UnkHitArray_ld4d054() : count(0) {}
    ~UnkHitArray_ld4d054() {
        for (u64 i = 0; i < count; ++i)
            begin()[i].~UnkHit_ld4d054();
        count = 0;
    }

    bool IsEmpty() const { return count == 0; }
    UnkHit_ld4d054* begin() { return reinterpret_cast<UnkHit_ld4d054*>(storage); }
    UnkHit_ld4d054* end() { return begin() + count; }
};

// The hits of one query (vtable g_unk_7101a75548).
struct UnkHitList_ld4d054 {
    void** vtable;
    UnkHitArray_ld4d054 hits;  // 0x8

    explicit UnkHitList_ld4d054(void** vtable_) : vtable(vtable_) {}
    ~UnkHitList_ld4d054() { vtable = g_unk_7101a75548 + 2; }
};

// The sweep's visitor (vtable g_unk_7101a862b8): keeps the hits against a direction.
struct UnkHitVisitor_ld4d054 : UnkHitList_ld4d054 {
    Vector3 direction;  // 0x48c
    f32 tolerance;      // 0x498

    UnkHitVisitor_ld4d054(Vector3 direction_, f32 tolerance_)
        : UnkHitList_ld4d054(g_unk_7101a862b8 + 2), direction(direction_), tolerance(tolerance_) {}
};

// Up to two collision trees.
struct UnkTreeList_ld4d054 {
    u32 count;
    u32 storage[2 * 2];  // 0x4, the pointers, two words each

    UnkTreeList_ld4d054(const UnkTreeList_ld4d054& o) {
        u32 n = o.count;
        __builtin_memcpy(storage, o.storage, n * sizeof(UnkTree*));
        count = n;
    }

    UnkTree** begin() { return reinterpret_cast<UnkTree**>(&storage); }
    UnkTree** end() { return begin() + count; }
    // Adds a tree; there must be room for it.
    void PushBack(UnkTree* tree) {
        u64 index = count;
        *reinterpret_cast<UnkTree**>(&storage[index * 2]) = tree;
        ++count;
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkHitVisitor_ld4d054, direction) == 0x48c, "UnkHitVisitor_ld4d054");

struct UnkHitSpan_ld4d054 {
    UnkHit_ld4d054* data;
    u64 count;

    explicit UnkHitSpan_ld4d054(UnkHitArray_ld4d054& hits) : data(hits.begin()), count(hits.count) {}

    UnkHit_ld4d054* begin() const { return data; }
    UnkHit_ld4d054* end() const { return data + count; }
};

struct UnkBounds_ld4d054 {
    Vector3 min;
    Vector3 max;

    // Whether an x is outside the bounds.
    bool IsOutsideX(f32 x) const { return x > max.x || x < min.x; }
};

struct UnkShape_ld4d054 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_ld4d054 vf_0x28(const void* body);
    u8 body[1];  // 0x8
};

struct UnkShapeOwner_ld4d054 {
    u8 pad_0x0[0x158];
    UnkShape_ld4d054* shape;
};

struct UnkMover_ld4d054;
struct UnkResult_ld4d054;

struct UnkStep_ld4d054 {
    f32 time;
    Vector3 position;  // 0x4
    Vector3 angles;    // 0x10
    u8 pad_0x1c[0x3c];
    f32 max_dot;     // 0x58
    f32 field_0x5c;  // 0x5c
};

struct UnkMove_ld4d054 {
    u8 pad_0x0[0x28];
    Vector3 delta;  // 0x28
    u8 pad_0x34[0x4];
    Vector3 direction;     // 0x38
    Vector3 shape_offset;  // 0x44
    Vector3 sweep;         // 0x50
    u8 pad_0x5c[0x4];
    f32 min_fraction;  // 0x60
};

// What to call with the hits, when set.
struct UnkHitCallback_ld4d054 {
    void* context;
    void (*fn)(void* context, const UnkHitSpan_ld4d054& hits, const UnkMover_ld4d054* mover,
               const UnkStep_ld4d054* step, const UnkMove_ld4d054* move, UnkResult_ld4d054* result);

    void operator()(const UnkHitSpan_ld4d054& hits, const UnkMover_ld4d054* mover, const UnkStep_ld4d054* step,
                    const UnkMove_ld4d054* move, UnkResult_ld4d054* result) const {
        fn(context, hits, mover, step, move, result);
    }
};

struct UnkMover_ld4d054 {
    u8 pad_0x0[0x4];
    bool clears_hit_behind;  // 0x4
    u32 mode;                // 0x8: 0 resolves one hit at a time, 1 all of them
    u8 pad_0xc[0x14];
    UnkHitCallback_ld4d054 callback;  // 0x20
    u8 pad_0x30[0x28];
    UnkTreeList_ld4d054 trees;  // 0x58
    bool uses_level_tree;       // 0x6c
    u32 mask;                   // 0x70
    u8 pad_0x74[0x8];
    Vector3 axis;  // 0x7c
};
static_assert(__builtin_offsetof(UnkMover_ld4d054, axis) == 0x7c, "UnkMover_ld4d054");

struct UnkResult_ld4d054 {
    u8 pad_0x0[0x8];
    UnkShapeOwner_ld4d054* owner;  // 0x8
    u8 pad_0x10[0x28];
    Vector3 position;  // 0x38
    u8 pad_0x44[0xc];
    f32 remaining_time;  // 0x50
    f32 field_0x54;
    u8 pad_0x58[0x960 - 0x58];
    UnkHit_ld4d054 hit;  // 0x960
};
static_assert(__builtin_offsetof(UnkResult_ld4d054, hit) == 0x960, "UnkResult_ld4d054");

// A weak handle: null once its object is gone.
struct UnkWeakHandle_ld4d054 {
    u8 pad_0x0[0x10];
    void* target;
};

struct UnkHitArray_l9ebbd8;
struct UnkHitEntry_l9ebbd8;
UnkHitEntry_l9ebbd8* fn_7100d4db00(UnkHitArray_l9ebbd8* self, UnkHitEntry_l9ebbd8* pos);  // Erases a hit.
void fn_7100d4de00(UnkHit_ld4d054* first, UnkHit_ld4d054* last);                          // Sorts by fraction.
// Resolves the movement against a hit; nonzero when done.
u32 fn_7100d4d924(UnkUnusedArg_b49 self, const UnkMover_ld4d054* mover, const UnkStep_ld4d054* step,
                  const UnkMove_ld4d054* move, const UnkHitSpan_ld4d054& hits, UnkHit_ld4d054* hit,
                  UnkResult_ld4d054* result);

static const f32 kEpsilon = 0x1p-23f;
static const f32 kMaxFloat = 3.40282347e+38f;

// A vector scaled, the scalar first.
inline Vector3 Scaled_ld4d054(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline f32 Dot(const Vector3& a, const UnkHitVec_ld5b268& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Whether a hit's normal is at most max_dot against the axis.
inline bool IsWithin_ld4d054(const UnkHit_ld4d054& hit, const Vector3& axis, f32 max_dot) {
    return Dot(-axis, hit.field_0x20) <= max_dot;
}

// Adds two vectors, one component at a time (out may be either).
inline void Add_ld4d054(Vector3& out, const Vector3& a, const Vector3& b) {
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
}

inline f32 Max_ld4d054(f32 a, f32 b) {
    return a < b ? b : a;
}

inline bool IsNearZero_ld4d054(f32 value, f32 tolerance) {
    return value - tolerance <= 0.0f && value + tolerance >= 0.0f;
}

inline const UnkStaticZero_b152& StaticZero_ld4d054() {
    static UnkStaticZero_b152 s_value asm("g_unk_71726b5354");
    return s_value;
}

inline void Release_ld4d054(UnkHitRef_ld5b268& ref) {
    if (UnkHitObject_ld5b268* old = ref.ptr) {
        if (--old->ref_count == 0)
            old->Delete();
        ref.ptr = nullptr;
    }
}

// A sweep of the shape, placed at a position, through each tree. Sets `any` to whether it hit anything.
struct UnkSweep_ld4d054 {
    Matrix44 placement;

    UnkSweep_ld4d054(const UnkMover_ld4d054* mover, UnkTreeList_ld4d054& trees, UnkShape_ld4d054* shape,
                     const Vector3& position, const Vector3& angles, const UnkMove_ld4d054* move,
                     UnkHitVisitor_ld4d054* visitor, bool& any)
        : placement(fn_71000791a8(position, angles, g_unk_710164baa4)) {
        f32 x = move->sweep.x;
        f32 y = move->sweep.y;
        CVector2D delta = {x, y};
        bool hit = false;
        if (!(IsNearZero_ld4d054(x, 0.001f) && IsNearZero_ld4d054(y, 0.001f))) {
            for (UnkTree** tree = trees.begin(); tree != trees.end(); ++tree)
                hit |= SweepShapeAgainstCollisionTree(*tree, mover->mask, reinterpret_cast<UnkShape*>(shape),
                                                      reinterpret_cast<const UnkMtx44*>(&placement),
                                                      reinterpret_cast<const Vec2*>(&delta), visitor, false);
        }
        any = hit;
    }
};

// The nearest hit; among hits at the same distance, the one that faces the movement most.
inline UnkHit_ld4d054* FindNearestHit(const UnkHitSpan_ld4d054& hits, const Vector3& direction) {
    UnkHit_ld4d054* nearest = nullptr;
    f32 nearest_fraction = kMaxFloat;
    f32 nearest_dot = kMaxFloat;
    for (UnkHit_ld4d054* hit = hits.begin(); hit != hits.end(); ++hit) {
        f32 dot = Dot(direction, hit->normal);
        f32 difference = hit->fraction - nearest_fraction;
        if (!nearest || difference < -kEpsilon || (difference < kEpsilon && dot < nearest_dot)) {
            nearest = hit;
            nearest_fraction = hit->fraction;
            nearest_dot = dot;
        }
    }
    return nearest;
}

// The hit whose normal is furthest along the axis, of those at most max_dot against it.
inline UnkHit_ld4d054* FindSupport(const UnkHitSpan_ld4d054& hits, const Vector3& axis, f32 max_dot) {
    UnkHit_ld4d054* best = nullptr;
    f32 best_dot = -1.0f;
    for (UnkHit_ld4d054* hit = hits.begin(); hit != hits.end(); ++hit) {
        if (IsWithin_ld4d054(*hit, axis, max_dot)) {
            f32 dot = Dot(axis, hit->field_0x20);
            if (!best || dot > best_dot || (dot == best_dot && hit->fraction < best->fraction)) {
                best = hit;
                best_dot = dot;
            }
        }
    }
    return best;
}

void fn_7100d4d054(void* self, const UnkMover_ld4d054* mover, const UnkStep_ld4d054* step, const UnkMove_ld4d054* move,
                   void* arg4, UnkResult_ld4d054* result) {
    UnkHitVisitor_ld4d054 visitor(move->sweep, 0.1f);
    if (step->time >= kEpsilon && LengthSq(move->delta) >= kEpsilon) {
        UnkShape_ld4d054* shape = result->owner->shape;
        UnkTreeList_ld4d054 trees(mover->trees);
        if (mover->uses_level_tree)
            trees.PushBack(static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820));

        bool any;
        UnkSweep_ld4d054 sweep(mover, trees, shape, step->position - move->shape_offset, step->angles, move, &visitor,
                               any);
        fn_7100d4de00(visitor.hits.begin(), visitor.hits.end());

        bool resolved = false;
        if (any) {
            while (!visitor.hits.IsEmpty()) {
                UnkHitSpan_ld4d054 span(visitor.hits);
                UnkHit_ld4d054* nearest = FindNearestHit(span, move->direction);
                switch (mover->mode) {
                case 0:
                    if (IsWithin_ld4d054(*nearest, mover->axis, step->max_dot))
                        result->hit = *nearest;
                    break;
                case 1:
                    if (UnkHit_ld4d054* support = FindSupport(span, mover->axis, step->max_dot))
                        result->hit = *support;
                    break;
                }
    
                f32 fraction = Max_ld4d054(nearest->fraction - move->min_fraction, 0.0f) / (1.0f - move->min_fraction);
                result->field_0x54 = Max_ld4d054(1.0f, step->field_0x5c * fraction);
                result->position = step->position;
                if (!IsNearZero_ld4d054(fraction, 0.00001f)) {
                    Vector3 moved = Scaled_ld4d054(fraction, move->delta);
                    if (LengthSq(moved) > 0.01f) {
                        f32 rest = Max_ld4d054(1.0f - fraction, 0.0f);
                        Add_ld4d054(result->position, moved - move->direction * 0.1f, result->position);
                        result->remaining_time = rest * step->time;
                    }
                }
    
                if (mover->mode == 0) {
                    if (fn_7100d4d924(UnkUnusedArg_b49(), mover, step, move, UnkHitSpan_ld4d054(visitor.hits), nearest, result)) {
                        resolved = true;
                        break;
                    }
                    fn_7100d4db00(reinterpret_cast<UnkHitArray_l9ebbd8*>(&visitor.hits),
                                  reinterpret_cast<UnkHitEntry_l9ebbd8*>(visitor.hits.begin()));
                    result->position = step->position;
                    result->remaining_time = step->time;
                } else {
                    if (mover->mode == 1) {
                        for (UnkHit_ld4d054* hit = visitor.hits.begin(); hit != visitor.hits.end(); ++hit)
                            fn_7100d4d924(UnkUnusedArg_b49(), mover, step, move, UnkHitSpan_ld4d054(visitor.hits), hit, result);
                    }
                    resolved = true;
                    break;
                }
            }
        }
        if (!resolved) {
            Add_ld4d054(result->position, move->delta, result->position);
            result->remaining_time = 0.0f;
        }

        const UnkWeakHandle_ld4d054* handle = reinterpret_cast<const UnkWeakHandle_ld4d054*>(result->hit.object.ptr);
        if (handle && handle->target && mover->clears_hit_behind) {
            UnkBounds_ld4d054 bounds = shape->vf_0x28(shape->body);
            Add_ld4d054(bounds.min, result->position, bounds.min);
            Add_ld4d054(bounds.max, result->position, bounds.max);
            if (bounds.IsOutsideX(result->hit.point.x)) {
                Release_ld4d054(result->hit.object);
                Release_ld4d054(result->hit.field_0x8);
                result->hit.flags = StaticZero_ld4d054().value;
            }
        }
    }
    if (mover->callback.fn)
        mover->callback(UnkHitSpan_ld4d054(visitor.hits), mover, step, move, result);
}

// Unit 270 (beside UnkTU270_Pool_ovb0254.cpp): places an object in the pool. Unless the pool is disabled or full it
// takes the next free entry, gives it the object, its kind and transform, fits its sphere and box round the object's
// bounds in world space, and puts it into (or, with `add` false, takes it out of) its kind's table. Returns whether
// the object was placed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkBoundsList.h"
#include "game/UnkPoolBox.h"
#include "game/UnkSphere.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

void fn_71001eb6b4(UnkNoArg, UnkBoundsList* list, UnkSphere* sphere);
void fn_71001eb7f0(UnkNoArg, UnkBoundsList* list, UnkPoolBox* box);
Vector3 fn_7100215ec4(UnkPoolBox* box);  // its minimum corner
Vector3 fn_7100215edc(UnkPoolBox* box);  // its maximum corner

constexpr u32 kPoolSize_l1eb0c0 = 25000;

struct UnkPlacedObject_l1eb0c0 {
    u8 pad_0x0[0x78];
    UnkBoundsList* bounds;  // 0x78
};

struct UnkPoolEntry_l1eb0c0 {
    UnkPlacedObject_l1eb0c0* object;
    base::math::Matrix44 matrix;  // 0x8
    UnkSphere sphere;             // 0x48
    UnkPoolBox box;               // 0x98
    s32 cellMin[3];               // 0xb8
    s32 cellMax[3];               // 0xc4
    s32 slot;                     // 0xd0: index in the slot table, or -1
    s32 kindSlot;                 // 0xd4: index in its kind's table, or -1
    s32 kind;                     // 0xd8
    u32 field_0xdc;

    void Reset() {
        field_0xdc = 0;
        object = nullptr;
        slot = -1;
        kindSlot = -1;
    }
};
static_assert(sizeof(UnkPoolEntry_l1eb0c0) == 0xe0, "entry layout");

struct UnkPool_l1eb0c0 {
    void* vtable;
    UnkPoolEntry_l1eb0c0* slots[kPoolSize_l1eb0c0];
    UnkPoolEntry_l1eb0c0 entries[kPoolSize_l1eb0c0];  // 0x30d48
    UnkPoolEntry_l1eb0c0* tableA[kPoolSize_l1eb0c0];  // 0x588048: the entries of kind 0
    UnkPoolEntry_l1eb0c0* tableB[kPoolSize_l1eb0c0];  // 0x5b8d88
    u8 pad_0x5e9ac8[0xac];
    u32 slotCount;  // 0x5e9b74
    u32 seenCount;  // 0x5e9b78
    u32 countA;     // 0x5e9b7c
    u32 countB;
    bool disabled;  // 0x5e9b84
    bool field_0x5e9b85;
    bool field_0x5e9b86;
    u8 changed;  // 0x5e9b87

    // Puts the entry into (or takes it out of) the table of its kind, as fn_71001eae28 does.
    bool SetInKind(UnkPoolEntry_l1eb0c0* entry, bool add) {
        if (!entry)
            return false;
        if (entry < entries || entry >= entries + kPoolSize_l1eb0c0)
            return false;
        s32 kind = entry->kind;
        UnkPoolEntry_l1eb0c0** table = kind == 0 ? tableA : tableB;
        u32* count = kind == 0 ? &countA : &countB;
        s32 kindSlot = entry->kindSlot;
        if (add) {
            if (kindSlot < 0) {
                changed = (kind == 0) | (changed != 0);
                entry->kindSlot = *count;
                table[*count] = entry;
                ++*count;
            }
        } else if (kindSlot >= 0 && kindSlot < (s32)*count) {
            changed = (kind == 0) | (changed != 0);
            u32 last = *count - 1;
            *count = last;
            s32 index = entry->kindSlot;
            UnkPoolEntry_l1eb0c0* moved = table[last];
            table[index] = moved;
            moved->kindSlot = index;
            table[*count] = entry;
            entry->kindSlot = -1;
        }
        return true;
    }
};
static_assert(__builtin_offsetof(UnkPool_l1eb0c0, tableA) == 0x588048, "pool layout");
static_assert(__builtin_offsetof(UnkPool_l1eb0c0, slotCount) == 0x5e9b74, "pool layout");
static_assert(__builtin_offsetof(UnkPool_l1eb0c0, changed) == 0x5e9b87, "pool layout");

static inline Vector3 TransformPoint_l1eb0c0(const base::math::Matrix44& matrix, const Vector3& point) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&matrix), &point);
}

static inline f32 Largest_l1eb0c0(const Vector3& v) {
    const f32 largest = v.x < v.y ? v.y : v.x;
    return largest < v.z ? v.z : largest;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71001eb0c0(UnkPool_l1eb0c0* self, UnkPlacedObject_l1eb0c0* object, Transform* xform, bool add, s32 kind,
                   UnkPoolEntry_l1eb0c0** out) {
    if (!self->disabled && self->slotCount < kPoolSize_l1eb0c0) {
        UnkPoolEntry_l1eb0c0* entry = self->slots[self->slotCount];
        entry->Reset();
        const u32 slot = self->slotCount++;
        entry->kind = kind;
        entry->slot = slot;
        entry->kindSlot = -1;
        entry->object = object;
        const base::math::Matrix44& matrix = *reinterpret_cast<const base::math::Matrix44*>(xform);
        base::math::CopyMatrix(&entry->matrix, matrix);
        fn_71001eb6b4(UnkNoArg(), object->bounds, &entry->sphere);
        fn_71001eb7f0(UnkNoArg(), object->bounds, &entry->box);

        // The sphere: its centre into world space, its radius by the largest scale.
        Vector3 scale = fn_7100076cec(xform);
        Vector3 center = entry->sphere.pos;
        center = TransformPoint_l1eb0c0(entry->matrix, center);
        const f32 radius = entry->sphere.radius * Largest_l1eb0c0(scale);
        fn_7100216978(&entry->sphere, &center);
        fn_710021693c(&entry->sphere, radius);

        // The box: the bounds of its eight corners in world space.
        UnkPoolBox* box = &entry->box;
        Vector3 lo = fn_7100215ec4(box);
        Vector3 hi = fn_7100215edc(box);
        Vector3 corners[8];
        for (s32 i = 0; i < 8; ++i) {
            corners[i].x = i & 1 ? hi.x : lo.x;
            corners[i].y = i & 2 ? hi.y : lo.y;
            corners[i].z = i & 4 ? hi.z : lo.z;
        }
        Vector3 min(3.40282347e+38f, 3.40282347e+38f, 3.40282347e+38f);
        Vector3 max(-3.40282347e+38f, -3.40282347e+38f, -3.40282347e+38f);
        for (s32 i = 0; i < 8; ++i) {
            const Vector3 p = TransformPoint_l1eb0c0(matrix, corners[i]);
            min.x = p.x < min.x ? p.x : min.x;
            min.y = p.y < min.y ? p.y : min.y;
            min.z = p.z < min.z ? p.z : min.z;
            max.x = p.x > max.x ? p.x : max.x;
            max.y = p.y > max.y ? p.y : max.y;
            max.z = p.z > max.z ? p.z : max.z;
        }
        box->SetMin(&min);
        box->SetMax(&max);

        *out = entry;
        self->SetInKind(entry, add);
        return true;
    }
    return false;
}

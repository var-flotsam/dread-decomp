// CBillboardCollisionComponent's unit (tools/tu_map.py): takes the last collider off the removed list
// for `key` (when its shape fits on screen at the key's position), places it there and maps it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/global/CRntVector.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "game/UnkTU67.h"
#include "game/UnkVec3Result.h"
#include "types.h"

struct UnkBillboardInfo_l72612c {
    u8 pad_0x0[0x20];
    u32 id;  // 0x20
};

struct UnkBillboardKey_l72612c {
    u8 pad_0x0[0x10];
    UnkBillboardInfo_l72612c* info;  // 0x10
};

// The collider's shape: its kind (2 is a square) and half its extent.
struct UnkBillboardShape_l72612c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    u8 pad_0x8[0xa0];
    f32 half_size;  // 0xa8
};

struct UnkBillboardEntry_l72612c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void SetTransform(const UnkMatrix44_7100078c9c& m);
    u8 pad_0x8[0x150];
    UnkBillboardShape_l72612c* shape;  // 0x158
};

// A flat map of colliders and their keys, grown by `step` through `allocator`.
struct UnkBillboardMap_l72612c {
    UnkBillboardEntry_l72612c** values;
    UnkBillboardKey_l72612c** keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) {
        if (count >= n)
            return;
        UnkBillboardEntry_l72612c** new_values = static_cast<UnkBillboardEntry_l72612c**>(
            allocator->Allocate((u64)n * sizeof(UnkBillboardEntry_l72612c*), 8, flags));
        UnkBillboardKey_l72612c** new_keys = static_cast<UnkBillboardKey_l72612c**>(
            allocator->Allocate((u64)n * sizeof(UnkBillboardKey_l72612c*), 8, flags));
        if (values) {
            memcpy(new_values, values, (u64)count * sizeof(UnkBillboardEntry_l72612c*));
            allocator->Free(values);
        }
        if (keys) {
            memcpy(new_keys, keys, (u64)count * sizeof(UnkBillboardKey_l72612c*));
            allocator->Free(keys);
        }
        values = new_values;
        keys = new_keys;
        capacity = n;
    }

    void Add(UnkBillboardKey_l72612c* key, UnkBillboardEntry_l72612c* value) {
        if (count == capacity)
            Reserve(capacity + step);
        keys[count] = key;
        values[count] = value;
        ++count;
    }
};

struct UnkBillboardCollision_l72612c {
    u8 pad_0x0[0x140];
    UnkBillboardMap_l72612c map;                                     // 0x140
    base::global::CRntVector<UnkBillboardEntry_l72612c*> removed;  // 0x168
    u8 pad_0x178[0x190 - 0x168 - sizeof(base::global::CRntVector<UnkBillboardEntry_l72612c*>)];
    base::global::CRntVector<u32> counters;  // 0x190
};
static_assert(__builtin_offsetof(UnkBillboardCollision_l72612c, removed) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkBillboardCollision_l72612c, counters) == 0x190, "layout");

static inline bool IsOnScreen(const UnkVec3Result& corner) {
    return IsPositionOnScreen(g_unk_7101d47300, &corner, 0, 0);
}

// Whether all four corners of the shape's square around the key are on screen.
static inline bool FitsOnScreen(UnkBillboardShape_l72612c* shape, UnkBillboardKey_l72612c* key) {
    if (shape && shape->GetKind() == 2) {
        const f32 r = shape->half_size;
        const UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
        return IsOnScreen(UnkVec3Result(r + pos.x, r + pos.y, pos.z)) &&
               IsOnScreen(UnkVec3Result(pos.x - r, r + pos.y, pos.z)) &&
               IsOnScreen(UnkVec3Result(r + pos.x, pos.y - r, pos.z)) &&
               IsOnScreen(UnkVec3Result(pos.x - r, pos.y - r, pos.z));
    }
    return true;
}

// CLEANUP(steering): barrier: keeps the second null test of the entry after the on-screen check
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkBillboardEntry_l72612c* fn_710072612c(UnkBillboardCollision_l72612c* self, UnkBillboardKey_l72612c* key) {
    if (self->removed.count == 0)
        return nullptr;
    UnkBillboardEntry_l72612c* entry = self->removed.data[self->removed.count - 1];
    if (!entry)
        return nullptr;
    if (!FitsOnScreen(entry->shape, key))
        entry = nullptr;
    // Barrier: the compiler must not know whether the entry is still set.
    asm("" : "+r"(entry));

    if (entry) {
        if (self->removed.count != 0)
            --self->removed.count;

        const UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
        entry->SetTransform(BuildTranslationMatrixFromVec3(reinterpret_cast<const base::math::Vector3&>(pos)));
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(entry), true);
        ++*fn_710008c504(&self->counters, key->info->id);
        self->map.Add(key, entry);
    }
    return entry;
}

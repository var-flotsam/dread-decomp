// CBillboardCollisionComponent's unit (tools/tu_map.py): takes the last collider off the removed list
// for `key` (when its shape fits on screen at the key's position), places it there and maps it.
// Names and layouts are placeholders.
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3Result.h"
#include "types.h"

struct UnkClone_fn_710008c504;
using UnkCounter_b66a4 = UnkCloneElem<UnkClone_fn_710008c504, 4>;
extern template UnkCounter_b66a4& base::global::CRntVector<UnkCounter_b66a4>::GrowAt(u32);

struct UnkStruct_71007455dc;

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
    void** vtable;
    u8 pad_0x8[0xa0];
    f32 half_size;  // 0xa8

    s32 GetKind() { return reinterpret_cast<s32 (*)(UnkBillboardShape_l72612c*)>(vtable[0x18 / 8])(this); }
};

struct UnkBillboardEntry_l72612c {
    void** vtable;
    u8 pad_0x8[0x150];
    UnkBillboardShape_l72612c* shape;  // 0x158

    void SetTransform(const UnkMatrix44_7100078c9c* m) {
        reinterpret_cast<void (*)(UnkBillboardEntry_l72612c*, const UnkMatrix44_7100078c9c*)>(vtable[0x78 / 8])(this,
                                                                                                              m);
    }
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
};

struct UnkBillboardCollision_l72612c {
    u8 pad_0x0[0x140];
    UnkBillboardMap_l72612c map;  // 0x140
    base::global::CRntVector<UnkBillboardEntry_l72612c*> removed;  // 0x168
    base::global::CRntVector<UnkCounter_b66a4> counters;  // 0x190
};
static_assert(__builtin_offsetof(UnkBillboardCollision_l72612c, removed) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkBillboardCollision_l72612c, counters) == 0x190, "layout");

struct UnkCorner_l72612c {
    f32 x;
    f32 y;
    f32 z;
};

static inline bool IsOnScreen(const UnkCorner_l72612c& corner) {
    return IsPositionOnScreen(g_unk_7101d47300, &corner, 0, 0);
}

UnkBillboardEntry_l72612c* fn_710072612c(UnkBillboardCollision_l72612c* self, UnkBillboardKey_l72612c* key) {
    if (self->removed.count == 0)
        return nullptr;
    UnkBillboardEntry_l72612c* entry = self->removed.data[self->removed.count - 1];

    UnkBillboardShape_l72612c* shape;
    if (entry && (shape = entry->shape) && shape->GetKind() == 2) {
        f32 r = shape->half_size;
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
        // All four corners of the square around the key must be on screen.
        bool visible = false;
        UnkCorner_l72612c c1 = {r + pos.x, r + pos.y, pos.z};
        if (IsOnScreen(c1)) {
            UnkCorner_l72612c c2 = {pos.x - r, r + pos.y, pos.z};
            if (IsOnScreen(c2)) {
                UnkCorner_l72612c c3 = {r + pos.x, pos.y - r, pos.z};
                if (IsOnScreen(c3)) {
                    UnkCorner_l72612c c4 = {pos.x - r, pos.y - r, pos.z};
                    visible = IsOnScreen(c4);
                }
            }
        }
        if (!visible)
            entry = nullptr;
    }

    if (entry) {
        if (self->removed.count != 0)
            --self->removed.count;

        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
        UnkMatrix44_7100078c9c m = BuildTranslationMatrixFromVec3(reinterpret_cast<const base::math::Vector3&>(pos));
        entry->SetTransform(&m);
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(entry), true);
        ++*reinterpret_cast<u32*>(&self->counters.GrowAt(key->info->id));

        UnkBillboardMap_l72612c& map = self->map;
        if (map.count == map.capacity) {
            u32 grown = map.step + map.count;
            if (map.count < grown) {
                UnkBillboardEntry_l72612c** values = static_cast<UnkBillboardEntry_l72612c**>(
                    map.allocator->Allocate((u64)grown * sizeof(UnkBillboardEntry_l72612c*), 8, map.flags));
                UnkBillboardKey_l72612c** keys = static_cast<UnkBillboardKey_l72612c**>(
                    map.allocator->Allocate((u64)grown * sizeof(UnkBillboardKey_l72612c*), 8, map.flags));
                if (map.values) {
                    __builtin_memcpy(values, map.values, (u64)map.count * sizeof(UnkBillboardEntry_l72612c*));
                    map.allocator->Free(map.values);
                }
                if (map.keys) {
                    __builtin_memcpy(keys, map.keys, (u64)map.count * sizeof(UnkBillboardKey_l72612c*));
                    map.allocator->Free(map.keys);
                }
                map.values = values;
                map.keys = keys;
                map.capacity = grown;
            }
        }
        map.keys[map.count] = key;
        map.values[map.count] = entry;
        ++map.count;
    }
    return entry;
}

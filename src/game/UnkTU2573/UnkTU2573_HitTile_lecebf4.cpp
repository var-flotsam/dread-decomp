// Unit 2573 (no reliable name): an attack hits a tile of a breakable group. The tile is hit or broken at once,
// or recorded in the attack's list of hits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cfloat>
#include <cstdlib>

#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "game/CBreakableTileGroup.h"
#include "game/CGrabComponent.h"
#include "game/CSamusGunComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkQueryObj.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTileRecord_ecebf4 {
    WeakHandle* handle;  // 0x0
    s32 id;              // 0x8
    u32 tile;            // 0xc
    f32 time;            // 0x10
};
static_assert(sizeof(UnkTileRecord_ecebf4) == 0x18, "layout");

struct UnkTileAttack_ecebf4 {
    u8 pad_0x0[0x20];
    u32 flags;  // 0x20
    u8 pad_0x24[0xd4];
    base::global::CRntVector<UnkTileRecord_ecebf4> records;  // 0xf8
    u8 pad_0x120[0x28];
    bool field_0x148;
};
static_assert(__builtin_offsetof(UnkTileAttack_ecebf4, field_0x148) == 0x148, "layout");

struct UnkTileGroupRef_ecebf4 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkTileHitInfo_ecebf4 {
    u8 pad_0x0[0x14];
    u8 point[0xc];   // 0x14
    u8 normal[0x1c];  // 0x20
    u8 flags;         // 0x3c
};
static_assert(__builtin_offsetof(UnkTileHitInfo_ecebf4, flags) == 0x3c, "layout");

struct UnkTileManagerSub_ecebf4 {
    u8 pad_0x0[0xd8];
    u32 mode;  // 0xd8
    bool field_0xdc;
};

struct UnkTilePlayer_ecebf4 {
    u8 pad_0x0[0x260];
    void* field_0x260;
};

static inline UnkTileManagerSub_ecebf4* Sub(UnkGameManager* manager) {
    return reinterpret_cast<UnkTileManagerSub_ecebf4*>(manager->field_0x1af8);
}

static inline bool DefaultResult(const UnkTileAttack_ecebf4* self) {
    return !(self->flags & 0x1000) && (self->flags & 0x08001400) != 0x1400;
}

static inline bool IsRecorded(UnkTileAttack_ecebf4* self, s32 id, u32 tile) {
    for (const UnkTileRecord_ecebf4& record : self->records) {
        if ((!record.handle || !record.handle->target) && (record.id == id || std::abs(record.id) == id) &&
            record.tile == tile)
            return true;
    }
    return false;
}

static inline void Record(UnkTileAttack_ecebf4* self, s32 id, u32 tile) {
    u32 count = self->records.count;
    u32 capacity = self->records.capacity;
    if (capacity <= count && self->records.step != 0)
        capacity = (count / self->records.step + 1) * self->records.step;
    if (static_cast<s32>(count) >= static_cast<s32>(capacity))
        for (;;) {
        }
    fn_710085c338(reinterpret_cast<base::global::CRntVector<UnkGunShot_ovb0070>*>(&self->records), capacity);
    UnkTileRecord_ecebf4& record = self->records.data[self->records.count];
    record.handle = nullptr;
    record.id = id;
    record.tile = tile;
    record.time = FLT_MAX;
    ++self->records.count;
}

bool fn_7100ecebf4(UnkTileAttack_ecebf4* self, UnkTileGroupRef_ecebf4* group, const void*, const void*,
                   UnkTileHitInfo_ecebf4* info, const void*, bool* found) {
    UnkGameManager* manager = g_unk_7101d47310;
    if (Sub(manager)->field_0xdc)
        return true;
    void* part = reinterpret_cast<UnkTilePlayer_ecebf4*>(fn_7100dec788(manager))->field_0x260;
    if (part && fn_710113d83c(part))
        return DefaultResult(self);
    *found = false;
    UnkQueryObj* obj;
    if (info->flags & 0x20)
        obj = reinterpret_cast<UnkQueryObj*>(fn_7100ca1ecc(
            reinterpret_cast<base::reflection::ReflectedObject*>(group), info->point, info->normal, true));
    else
        obj = reinterpret_cast<UnkQueryObj*>(fn_7100ca1ecc(
            reinterpret_cast<base::reflection::ReflectedObject*>(group), info->point, nullptr, true));
    if (!obj)
        return DefaultResult(self);
    if (IsRecorded(self, group->id, obj->field_0x0)) {
        *found = true;
    } else if (obj->state != 2) {
        if (fn_7100c9e960(obj) <= 1) {
            fn_7100c9ea08(obj);
            fn_7100c9e6ac(obj, 2, false, false);
        } else {
            Record(self, group->id, obj->field_0x0);
            switch (Sub(g_unk_7101d47310)->mode) {
            case 0:
                fn_7100c9e6ac(obj, 1, false, false);
                break;
            case 1:
                if (!(self->flags & 0x08207001))
                    fn_7100c9e6ac(obj, 1, false, false);
                break;
            }
            if (!self->field_0x148)
                return DefaultResult(self);
            return false;
        }
    }
    return !self->field_0x148;
}

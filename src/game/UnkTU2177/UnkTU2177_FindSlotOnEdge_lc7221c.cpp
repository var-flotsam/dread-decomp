// Unit 2177: finds, after a given index, the first free target of a list whose world is a path pool (kind
// 0x10), whose handle gives a wanted path and whose position lies on an edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU109.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkWorld_lc7221c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // its kind
    UnkPool_0x48* Paths() { return reinterpret_cast<UnkPool_0x48*>(paths); }

    u8 pad_0x8[0xa0];
    u8 paths[8];  // 0xa8
};

struct UnkWorldOwner_lc7221c {
    u8 pad_0x0[0x158];
    UnkWorld_lc7221c* world;  // 0x158
};

struct UnkWorldHolder_lc7221c {
    u8 pad_0x0[0x10];
    UnkWorldOwner_lc7221c* owner;  // 0x10
};

// Where a target is.
struct UnkPlace_lc7221c {
    CVector3D pos;  // 0x0
    CVector3D field_0xc;
    CVector3D field_0x18;
    f32 field_0x24;
    bool on_path : 1;  // 0x28
    f32 field_0x2c;
};

// A target, and whether it was used already.
struct UnkTargetEntry_lc7221c {
    UnkTargetEntry_lc7221c() : holder(nullptr), field_0x8(nullptr), handle(-1), place(), used(false) {}

    UnkWorldHolder_lc7221c* holder;  // 0x0
    void* field_0x8;
    u32 handle;              // 0x10
    UnkPlace_lc7221c place;  // 0x14
    u32 field_0x44;          // not set by the constructor
    bool used;               // 0x48
};
static_assert(sizeof(UnkTargetEntry_lc7221c) == 0x50, "UnkTargetEntry_lc7221c layout");

// The entries follow the count in place; the capacity is not known here.
struct UnkTargetList_lc7221c {
    u32 count;
    alignas(4) u8 storage[1];

    UnkTargetEntry_lc7221c* Data() { return reinterpret_cast<UnkTargetEntry_lc7221c*>(storage); }

    // The entry at `index`; the list grows to hold it.
    UnkTargetEntry_lc7221c& At(u64 index) {
        u64 needed = index + 1;
        if (count < needed) {
            for (u64 i = count; i < needed; ++i)
                new (&Data()[i]) UnkTargetEntry_lc7221c();
            count = needed;
        }
        return Data()[index];
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100c7221c(void* self, const UnkSegment2D* edge, UnkStruct_0x48* path, u32 start,
                   UnkTargetList_lc7221c* list, u32* out) {
    u32 count = list->count;
    for (u32 i = start + 1; i < count; ++i) {
        if (!list->At(i).used) {
            UnkWorld_lc7221c* world = list->At(i).holder->owner->world;
            if ((world != nullptr) & (world->vf_0x18() == 0x10)) {
                if (list->At(i).place.on_path) {
                    UnkStruct_0x48* target_path = ResolveHandleToPoolSlot(world->Paths(), list->At(i).handle);
                    CVector2D point;
                    fn_710007b430(&point, &list->At(i).place.pos);
                    bool on_edge = fn_7100125c64(edge, &point, true, 0.01f);
                    if (target_path == path && on_edge) {
                        *out = i;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

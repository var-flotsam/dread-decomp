// Unit 2177: from a start node, finds a later node on the same shape (of a kind 0x10 world) whose position
// meets the start node's position moved by its owner's translation, and marks both as used.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkWorld_lc6e18c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // its kind
    u8 pad_0x8[0xa0];
    UnkPool_0x48 pool;  // 0xa8
};

struct UnkWorldOwner_lc6e18c {
    u8 pad_0x0[0x158];
    UnkWorld_lc6e18c* world;  // 0x158
};

struct UnkWorldHolder_lc6e18c {
    u8 pad_0x0[0x10];
    UnkWorldOwner_lc6e18c* owner;  // 0x10
};

// Where a node is.
struct UnkPlace_lc6e18c {
    CVector3D pos;  // 0x0
    CVector3D field_0xc;
    CVector3D field_0x18;
    f32 field_0x24;
    u32 flags;  // 0x28
    f32 field_0x2c;
};

// A node, and whether it was used already.
struct UnkNode_lc6e18c {
    UnkNode_lc6e18c() : holder(nullptr), field_0x8(nullptr), handle(-1), place(), used(false) {}

    UnkWorldHolder_lc6e18c* holder;  // 0x0
    void* field_0x8;
    u32 handle;              // 0x10
    UnkPlace_lc6e18c place;  // 0x14
    u32 field_0x44;          // not set by the constructor
    bool used;               // 0x48
};
static_assert(sizeof(UnkNode_lc6e18c) == 0x50, "UnkNode_lc6e18c layout");

// The nodes follow the count in place; the capacity is not known here.
struct UnkNodeList_lc6e18c {
    u32 count;
    alignas(4) u8 storage[1];

    UnkNode_lc6e18c* Data() { return reinterpret_cast<UnkNode_lc6e18c*>(storage); }

    // The node at `index`; the list grows to hold it.
    UnkNode_lc6e18c& At(u32 index) {
        u32 needed = index + 1;
        if (needed > count) {
            for (u64 i = count; i < needed; ++i)
                new (&Data()[i]) UnkNode_lc6e18c();
            count = needed;
        }
        return Data()[index];
    }
};

template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

static inline bool IsNear(f32 a, f32 b) {
    return a - 1e-5f <= b && a + 1e-5f >= b;
}

static inline CVector3D Translation(const base::math::Matrix44& transform) {
    CVector3D translation;
    translation.x = transform.m[3];
    translation.y = transform.m[7];
    translation.z = transform.m[11];
    return translation;
}

// Marks the node at `start` and the first unused one from `first` that is on `slot` at `point`; `first` is below `count`.
static inline bool JoinFrom(UnkNodeList_lc6e18c* nodes, u32 start, u32 first, u32 count, const UnkStruct_0x48* slot,
                            const CVector2D& point) {
    u32 i = first;
    do {
        if (!nodes->At(i).used) {
            UnkWorld_lc6e18c* world = nodes->At(i).holder->owner->world;
            if ((world != nullptr) & (world->vf_0x18() == 0x10)) {
                if (nodes->At(i).place.flags & 1) {
                    UnkStruct_0x48* found = ResolveHandleToPoolSlot(&world->pool, nodes->At(i).handle);
                    CVector2D other;
                    fn_710007b430(&other, &nodes->At(i).place.pos);
                    if (IsNear(point.x, other.x) && IsNear(point.y, other.y) && found == slot) {
                        nodes->At(start).used = true;
                        nodes->At(i).used = true;
                        return true;
                    }
                }
            }
        }
    } while (++i < count);
    return false;
}

bool fn_7100c6e18c(UnkNoArg, UnkStruct_0x48* slot, u32 start, UnkNodeList_lc6e18c* nodes) {
    u32 count = nodes->count;
    CVector2D point;
    fn_710007b430(&point, &nodes->At(start).place.pos);
    UnkWorldHolder_lc6e18c* holder = nodes->At(start).holder;
    CVector2D offset;
    fn_710007b430(&offset, AddressOf(Translation(fn_7100d36a2c(
                               reinterpret_cast<UnkShape*>(holder != nullptr ? holder->owner : nullptr)))));
    point.x = offset.x + point.x;
    point.y = offset.y + point.y;

    u32 first = start + 1;
    if (first >= count)
        return false;
    return JoinFrom(nodes, start, first, count, slot, point);
}

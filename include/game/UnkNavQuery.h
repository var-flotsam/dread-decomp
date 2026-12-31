#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/CVector.h"
#include "game/UnkNavActor.h"
#include "game/UnkNavCallback.h"
#include "game/UnkNavMeshCallback.h"
#include "game/UnkNavMeshHits.h"
#include "types.h"

struct UnkNavMeshSideSegment;  // include/game/UnkNavMeshCell.h

using UnkNavSideFilter = UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>;
using UnkNavSegmentCallback = UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>;

// The query's hits: a count with the storage of up to 16 behind it.
struct UnkNavQueryHits {
    u32 count;
    u8 storage[16 * sizeof(UnkNavMeshHit)];

    UnkNavMeshHit* items() { return reinterpret_cast<UnkNavMeshHit*>(storage); }
    // The same, as the functions that take a list of any capacity want it.
    UnkNavMeshHits* List() { return reinterpret_cast<UnkNavMeshHits*>(this); }
    // The hit at `i`, constructing the ones up to it first when the list is shorter.
    UnkNavMeshHit& At(u32 i) {
        const u32 needed = i + 1;
        if (needed > count) {
            for (u32 j = count; j < needed; ++j)
                new (&items()[j]) UnkNavMeshHit;
            count = needed;
        }
        return items()[i];
    }
};
static_assert(sizeof(UnkNavQueryHits) == 0xc4, "UnkNavQueryHits layout");

// A navigation query of an actor, from a start point to a goal on the navigation mesh.
struct UnkNavQuery {
    UnkNavCallback field_0x0;
    UnkNavSideFilter filter;
    UnkNavCallback field_0x20;
    UnkNavCallback field_0x30;
    UnkNavSegmentCallback field_0x40;
    UnkNavActor* actor;
    u8 pad_0x58[0x8];
    u32 flags;
    u8 pad_0x64[0x4];
    u32 field_0x68;
    u32 field_0x6c;
    base::math::CVector2D start;
    s16 start_cell;
    u8 pad_0x7a[0x6];
    bool field_0x80;
    u8 pad_0x81[0x3];
    base::math::CVector2D goal;
    u16 goal_cell;
    u8 pad_0x8e[0x2];
    UnkNavQueryHits hits;
    u8 pad_0x154[0x4];
    u8 field_0x158;
    u8 pad_0x159[0x7];
    u8 direction[0x28];  // UnkDirectionFilter
    void* group;  // +0x188
    u64 field_0x190;
    void* field_0x198;
    u8 pad_0x1a0[0x18];
};
static_assert(__builtin_offsetof(UnkNavQuery, actor) == 0x50, "UnkNavQuery placeholder layout");
static_assert(__builtin_offsetof(UnkNavQuery, hits) == 0x90, "UnkNavQuery placeholder layout");
static_assert(__builtin_offsetof(UnkNavQuery, field_0x158) == 0x158, "UnkNavQuery placeholder layout");
static_assert(__builtin_offsetof(UnkNavQuery, group) == 0x188, "UnkNavQuery placeholder layout");

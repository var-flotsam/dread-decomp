#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkNavActor.h"
#include "game/UnkNavCallback.h"
#include "game/UnkNavMeshCallback.h"
#include "game/UnkNavMeshHits.h"
#include "types.h"

struct UnkNavMeshSideSegment;  // include/game/UnkNavMeshCell.h

using UnkNavSideFilter = UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>;
using UnkNavSegmentCallback = UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>;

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
    UnkNavMeshHits hits;  // up to 16, from +0x94
    u8 field_0x94[0xc0];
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

#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "types.h"

// The members of an edge fn_71002afbe4 returns: a side's length and direction.
struct UnkNavMeshEdge_71002afbe4 {
    u8 pad_0x0[0x8];
    f32 length;                       // 0x8
    base::math::CVector2D direction;  // 0xc
};

// A cell of the navigation mesh as an element (0x70 bytes) of its array.
struct UnkNavMeshCell_0x70 {
    u8 unk_0x0[0x70];

    UnkNavMeshCell* Get() { return reinterpret_cast<UnkNavMeshCell*>(this); }
    const UnkNavMeshEdge_71002afbe4* Edge(const u8& side) {
        return reinterpret_cast<const UnkNavMeshEdge_71002afbe4*>(fn_71002afbe4(Get(), &side));
    }
};

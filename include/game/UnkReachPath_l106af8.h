#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkTU108.h"
#include "types.h"

struct UnkReachPath_l106af8 {
    base::math::CVector3D* vertices;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;
    f32 length;   // 0x28
    u8 closed;    // 0x2c
    bool dirty;   // 0x2d
    u64 bounds_min;  // 0x30, two floats
    u64 bounds_max;  // 0x38, two floats
    u32 state;       // 0x40

    UnkReachPath_l106af8(const UnkReachPath_l106af8& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&other));
        length = other.length;
        closed = other.closed;
        dirty = true;
        bounds_min = 0x7f7fffff7f7fffffull;
        bounds_max = 0xff7fffffff7fffffull;
        state = other.state;
    }
    ~UnkReachPath_l106af8() { reinterpret_cast<base::global::CRntVector<base::math::Vector3>*>(this)->Free(); }

    u32 EdgeCount() const {
        u32 n = count;
        bool open = closed == 0;
        return n - ((n != 0) & open);
    }
    const base::math::CVector2D& Point(u32 i) const { return *reinterpret_cast<const base::math::CVector2D*>(&vertices[i]); }
    // The end of edge `i`: the next vertex, or the first one after the last.
    const base::math::CVector2D& EdgeEnd(u32 i) const { return count - 1 == i ? Point(0) : Point(i + 1); }
    UnkSegment2D Edge(u32 i) const { return UnkSegment2D(Point(i), EdgeEnd(i)); }
};
static_assert(sizeof(UnkReachPath_l106af8) == 0x48, "UnkReachPath_l106af8 layout");

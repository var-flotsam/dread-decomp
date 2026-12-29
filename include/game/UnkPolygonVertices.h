#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkTU108.h"
#include "types.h"

// The vertex array of a polygon, in base::global::CRntVector's layout.
struct UnkPolygonVertices {
    base::math::CVector3D* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkPolygonVertices(u32 flags)
        : data(nullptr), count(0), capacity(0), step(10), field_0x14(true), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkPolygonVertices(const UnkPolygonVertices& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&other));
    }
    void Free() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

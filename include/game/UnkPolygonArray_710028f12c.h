#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/CPolygonCollection2D.h"
#include "game/UnkPolygonVertices.h"
#include "game/UnkTU108.h"
#include "types.h"

// A polygon: its vertex array, then a float, flags, bounds and a word.
struct UnkPolygon_710028f12c {
    UnkPolygonVertices vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool field_0x2d;
    u8 pad_0x2e[2];
    base::math::CVector2D bounds_min;  // 0x30
    base::math::CVector2D bounds_max;  // 0x38
    u32 field_0x40;
    u32 pad_0x44;

    UnkPolygon_710028f12c()
        : vertices(7), field_0x28(0.0f), closed(false), field_0x2d(true), bounds_min{3.4028235e38f, 3.4028235e38f},
          bounds_max{-3.4028235e38f, -3.4028235e38f}, field_0x40(0) {}
    UnkPolygon_710028f12c(const UnkPolygon_710028f12c& other)
        : vertices(other.vertices), field_0x28(other.field_0x28), closed(other.closed), field_0x2d(true),
          bounds_min{3.4028235e38f, 3.4028235e38f}, bounds_max{-3.4028235e38f, -3.4028235e38f},
          field_0x40(other.field_0x40) {}
    ~UnkPolygon_710028f12c() { vertices.Free(); }

    void AddVertex(const base::math::CVector3D& point) {
        fn_7100118b94(this, reinterpret_cast<UnkVec3_71003e6530*>(const_cast<base::math::CVector3D*>(&point)));
    }
    const base::math::CVector2D& Position(u32 i) const {
        return reinterpret_cast<const base::math::CVector2D&>(vertices.data[i]);
    }
    // Marks the polygon as closed.
    void SetClosed() { fn_7100119f98(reinterpret_cast<UnkTileOutline*>(this), true); }

    // The number of edges: one per vertex when closed, one fewer otherwise.
    u32 EdgeCount() const { return vertices.count - (!closed && vertices.count != 0 ? 1 : 0); }
    // The edge from vertex i to the next one (the first after the last).
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(Position(i), vertices.count - 1 == i ? Position(0) : Position(i + 1));
    }
};
static_assert(sizeof(UnkPolygon_710028f12c) == 0x48, "UnkPolygon_710028f12c layout");

// An array of polygons in base::global::CRntVector's layout, then a flag that Add sets.
struct UnkPolygonArray_710028f12c {
    UnkPolygon_710028f12c* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
    u8 pad_0x28[0x10];
    bool field_0x38;

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");

    bool HasEdge(const UnkSegment2D& segment) const {
        return fn_7100124f84(reinterpret_cast<const UnkPolygonArray_l124f84*>(this), &segment, false, 0.001f);
    }

    // Appends a copy of the polygon, growing the array to the next multiple of its step.
    void Add(const UnkPolygon_710028f12c& polygon) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if (static_cast<s32>(n) >= static_cast<s32>(new_capacity))
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkPolygon_710028f12c(polygon);
        ++count;
        field_0x38 = true;
    }
};

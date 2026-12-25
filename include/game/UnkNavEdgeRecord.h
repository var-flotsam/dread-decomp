#pragma once

// A navigation-mesh cell's edge record and its table (translation unit 367 of data/tu_map.csv).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "types.h"

// A point of an edge record, copied component by component.
struct UnkNavEdgePoint {
    f32 x, y;

    UnkNavEdgePoint() : x(0.0f), y(0.0f) {}
    UnkNavEdgePoint(const base::math::CVector2D& v) : x(v.x), y(v.y) {}
    UnkNavEdgePoint(const UnkNavEdgePoint& other) : x(other.x), y(other.y) {}
    UnkNavEdgePoint& operator=(const UnkNavEdgePoint& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// The edge record (UnkNavMeshEdge's layout, with the members this unit sets).
struct UnkNavEdgeRecord {
    u8 index;
    u16 neighbour;
    u8 field_0x4;
    f32 field_0x8;
    UnkNavEdgePoint field_0xc;
    u64 field_0x18[4] = {};

    UnkNavEdgeRecord() : index(0xff), neighbour(0xffff), field_0x4(0xff), field_0x8(0.0f) {}
    UnkNavEdgeRecord(UnkNavEdgePoint field_0xc_, u8 index_, u16 neighbour_, u8 field_0x4_, f32 field_0x8_)
        : index(index_), neighbour(neighbour_), field_0x4(field_0x4_), field_0x8(field_0x8_), field_0xc(field_0xc_) {}
};
static_assert(sizeof(UnkNavEdgeRecord) == 0x38, "UnkNavEdgeRecord placeholder layout");

using UnkNavEdgeVector = base::global::CRntVector<UnkNavEdgeRecord>;

// Resizes the table to `n` records.
void fn_71002b0e78(UnkNavEdgeVector* v, u32 n);

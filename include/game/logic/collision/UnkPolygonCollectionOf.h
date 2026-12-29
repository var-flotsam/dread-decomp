#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A collection shape's polygons. `Polygon` is each source's own view of a polygon.
template <class Polygon>
struct UnkPolygonListOf {
    Polygon* data;
    u32 count;

    Polygon* begin() const { return data; }
    Polygon* end() const { return data + count; }
};

// The polygon collection shape, as unit 2509's pair tests walk it.
template <class Polygon>
struct UnkPolygonCollectionOf {
    u8 pad_0x0[0x98];
    u8 field_0x98;
    u8 pad_0x99[0xf];
    UnkPolygonListOf<Polygon> polygons;  // 0xa8
};

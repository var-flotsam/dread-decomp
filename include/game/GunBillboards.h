#pragma once

// What CGun's header needs beyond the reflected types: the billboards a gun draws. No RTTI, reflected type or
// string names either type; the names are inferred from use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <array>

#include "base/color/CColor4F.h"
#include "base/math/CVector.h"
#include "types.h"

// The scene node a gun adds to the render manager for a billboard, with the billboard at +0x128 (created by
// fn_71008366fc). Only pointers to it are used here.
struct BillboardNode;

// One quad of a billboard, as the billboard's drawing reads it (fn_71001b5348): its corners lie around
// `position`, off it by the billboard's size times the scales. A quad with a zero scale is not drawn; a negative
// scale mirrors the texture's cell.
struct BillboardInstance {
    base::math::CVector3D position;
    base::color::CColor4F color;
    f32 field_0x1c;   // the constructor leaves it unset; the drawing reads the word as a packed colour in mode 3
    u8 cell_column;   // 0x20: the cell of the texture's grid it shows
    u8 cell_row;      // 0x21
    s8 width_scale;   // 0x22
    s8 height_scale;  // 0x23
    bool field_0x24;  // cleared by the constructor; the drawing reads the byte as a turn, 255 for a full one
};
static_assert(sizeof(BillboardInstance) == 0x28, "BillboardInstance layout");

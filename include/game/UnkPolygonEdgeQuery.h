#pragma once

// Unit 108's nearest-edge query on a 2D polygon (fn_7100117ba0, tools/tu_map.py unit 108), as the callers
// that pass it callbacks declare it: the edge nearest `point`, the parameter along it, the closest point and
// its distance, with an optional point filter and an edge visitor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

struct UnkPolygon2D;
using UnkPointFilter = std::function<bool(const base::math::CVector2D&)>;
using UnkEdgeVisitor = std::function<void(u32, const UnkSegment2D&)>;
// Checked here so that both are complete types in every unit that names the query.
static_assert(sizeof(UnkPointFilter) == sizeof(UnkEdgeVisitor), "std::function layout");

void fn_7100117ba0(const UnkPolygon2D* polygon, const base::math::CVector2D* point, s32* edge, f32* t,
                   base::math::CVector2D* closest, f32* distance, bool flag, UnkPointFilter filter,
                   UnkEdgeVisitor visit);
// The same query with the distance itself rather than its square (src/base/spatial/UnkPolygon2D.cpp).
void fn_7100117f98(const UnkPolygon2D* polygon, const base::math::CVector2D* point, s32* edge, f32* t,
                   base::math::CVector2D* closest, f32* distance, bool flag, UnkPointFilter filter,
                   UnkEdgeVisitor visit);

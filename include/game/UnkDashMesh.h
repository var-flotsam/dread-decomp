#pragma once

// The mesh of a dashed line or a quad (src/game/UnkDashedPathMesh.cpp fills it; the minimap,
// src/game/CMinimapData.cpp, draws with it): its vertices, the triangles' indices and the 2D
// bounds of the vertices.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkXformNode.h"
#include "types.h"

// A vertex: a position and its depth (base::math::Vector3 of game/UnkXformNode.h, copied word by word).
using UnkMeshVertex = base::math::Vector3;

struct UnkDashMesh {
    base::global::CRntVector<UnkMeshVertex> vertices;
    base::global::CRntVector<u16> indices;
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};
static_assert(__builtin_offsetof(UnkDashMesh, min_x) == 0x50, "UnkDashMesh placeholder layout");
void fn_7100149810(base::global::CRntVector<UnkMeshVertex>* self, const UnkMeshVertex* v);

#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/navmesh/UnkNavMeshCell_0x70.h"
#include "game/navmesh/UnkNavMesh_l27b144.h"
#include "types.h"

struct UnkNavMesh;

// The cell at index `id` of the mesh's array at +0x290.
inline UnkNavMeshCell_0x70* UnkNavMeshCellAt(UnkNavMesh* mesh, u16 id) {
    return reinterpret_cast<UnkNavMeshCell_0x70*>(&reinterpret_cast<UnkNavMesh_l27b144*>(mesh)->cells[id]);
}

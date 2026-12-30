#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkParallelFind.h"
#include "game/navmesh/UnkNavMesh_7100771064.h"

// The mesh's value at the key, or null.
inline base::global::CRntVector<UnkIdKindKey>* GetValue_7100a4f1f0(UnkNavMesh_7100771064* mesh,
                                                                   const base::global::CStrId& key) {
    base::global::CRntVector<UnkIdKindKey>* value = UnkParallelFindSlot(mesh, key);
    return value != &mesh->values[mesh->count] ? value : nullptr;
}

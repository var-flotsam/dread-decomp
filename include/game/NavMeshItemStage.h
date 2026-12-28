#pragma once

// What CNavMeshItemStage keeps beyond the engine's types (the names are inferred; the script functions of
// CNavMeshItemComponent, "CreateStage", "AddStageCollider", "SetStageSide" and "ChangeStage", give the words).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// A part of the navigation mesh that ids switch off and on: fn_71002b3aa0 takes one, whether to switch it, and an id.
// The stage switches its own when it starts (fn_71009c5d6c) and ends (fn_71009c6220). Not laid out here.
struct NavMeshRegion;

// One collider of a stage: its name among the owner's colliders (fn_71008640a4 looks it up in slots 0x18 and 0x20) and
// a flag that CNavMeshItemStage_AppendIdEntry clears.
struct NavMeshStageCollider {
    base::global::CStrId name;
    bool field_0x8;
};
static_assert(sizeof(NavMeshStageCollider) == 0x10, "NavMeshStageCollider layout");

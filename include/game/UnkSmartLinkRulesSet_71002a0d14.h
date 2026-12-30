#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAssetRef_117d4d0.h"
#include "game/UnkLinkPath.h"

// A navmesh::CDynamicSmartLinkGroup::SDynamicSmartLinkRulesSet (0x10 bytes): a file path id and a counted reference
// to an asset.
struct UnkSmartLinkRulesSet_71002a0d14 {
    UnkLinkPath path;
    UnkAssetRef_117d4d0 object;
};

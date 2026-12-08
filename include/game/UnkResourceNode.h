#pragma once

#include "base/core/CAsset.h"
#include "game/UnkResourceKey.h"

struct UnkResourceNode {
    UnkKeyObject* key;
    base::core::CAsset* value;
    UnkResourceNode* next;
};

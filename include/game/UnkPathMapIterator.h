#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/ChainedHashSet.h"
#include "game/UnkPathNode.h"
#include "types.h"

using UnkPathMap = base::global::ChainedHashSet<UnkPathNode>;

// Stops (node null) at the end or once the map has changed.
struct UnkPathMapIterator {
    UnkPathMap* map;
    UnkPathNode* node;
    u32 bucket;
    u32 modification;

    __attribute__((always_inline)) explicit UnkPathMapIterator(UnkPathMap* map)
        : map(map), node(map->first_node), bucket(map->first_bucket), modification(map->version) {}

    __attribute__((always_inline)) void Next() {
        if (map->version != modification) {
            node = nullptr;
            return;
        }
        node = node->next;
        if (!node) {
            while (!node) {
                if (++bucket >= map->buckets.count) {
                    node = nullptr;
                    break;
                }
                node = map->buckets.data[bucket];
            }
        }
    }
};

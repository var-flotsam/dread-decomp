#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/ChainedHashSet.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2566.h"
#include "types.h"

void fn_7100eb3d9c(char* value);  // destroys a node

// The hash set of the minimap's icon nodes; clearing it destroys each node and frees it.
struct UnkMinimapIconSet : base::global::PooledChainedHashSet<UnkMinimapIconNode> {
    void Clear() {
        if (node_count) {
            const u32 n = buckets.count;
            for (u32 i = 0; i < n; ++i) {
                UnkMinimapIconNode* node = *reinterpret_cast<UnkMinimapIconNode**>(
                    fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(this), i));
                while (node) {
                    UnkMinimapIconNode* next = node->next;
                    fn_7100eb3d9c(reinterpret_cast<char*>(node));
                    node_allocator->Free(node);
                    ++version;
                    node = next;
                }
            }
            memset(buckets.data, 0, (u64)buckets.capacity * sizeof(void*));
            node_count = 0;
            first_node = nullptr;
            first_bucket = -1;
        }
    }
};

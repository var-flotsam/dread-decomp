// A hashed set's erase at an iterator, in the minimap manager's unit: the same as the string
// pool's erase (fn_7100080a00, src/base/global/fn_7100080a00.cpp) with this set's bucket accessor
// (fn_7100eb3814) and node destructor (fn_7100eb3d9c). Unlinks the node from its bucket, moves
// the first non-empty bucket and first node on if they were this one's, destroys the node's
// value and frees the node; a stale iterator is reset to the end first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/ChainedHashSet.h"
#include "base/global/StringPoolInternals.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2566.h"

using base::global::UnkPoolIter;

// The address of a bucket (declared as src/game_aca57c/fn_7100e9bf60.cpp does).
struct UnkRecord_e9bf60;
struct UnkRecordBuckets;
static inline char** Bucket(char* set, u32 bucket) {
    return reinterpret_cast<char**>(fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(set), bucket));
}
void fn_7100eb3d9c(char* value);              // the node's destructor (its value is at 0; the link at 0x15f8)

void CMinimapManager_EraseHashSetNodeAtIterator(char* set, UnkPoolIter* it) {
    u32 bucket;
    if (it->ref.set &&
        reinterpret_cast<base::global::PooledChainedHashSet<UnkMinimapIconNode>*>(it->ref.set)->version ==
            it->ref.version) {
        bucket = it->ref.bucket;
    } else {
        bucket = -1;
        it->prev = nullptr;
        it->ref.set = nullptr;
        it->node = nullptr;
        it->ref.bucket = -1;
    }
    char** slot = Bucket(set, bucket);
    char* node = it->node;
    if (!node)
        return;
    char* prev = it->prev;
    auto* nodes = reinterpret_cast<base::global::PooledChainedHashSet<UnkMinimapIconNode>*>(set);
    u32& first = nodes->first_bucket;
    u32& count = nodes->buckets.count;
    char*& first_node = reinterpret_cast<char*&>(nodes->first_node);
    if (*slot == node) {
        *slot = reinterpret_cast<char*>(reinterpret_cast<UnkMinimapIconNode*>(node)->next);
        if (bucket == first) {
            for (u32 b = bucket; b < count && !*Bucket(set, b); b = ++first) {
            }
            if (node == first_node)
                first_node = first < count ? *Bucket(set, first) : nullptr;
        }
    }
    if (prev)
        reinterpret_cast<UnkMinimapIconNode*>(prev)->next = reinterpret_cast<UnkMinimapIconNode*>(node)->next;
    --nodes->node_count;
    fn_7100eb3d9c(node);
    nodes->node_allocator->Free(node);
    ++nodes->version;
}

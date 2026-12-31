// The string pool set's erase at an iterator (fn_71000803a4 builds it): unlinks the node from
// its bucket, moves the set's first non-empty bucket and first node on if they were this one's,
// destroys the node's string buffer and frees the node. An iterator from before the set's last
// change (its modification count differs) is reset to the end first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/StringPoolInternals.h"

using base::global::StringPoolNode;
using base::global::StringPoolSet;
using base::global::UnkPoolIter;

void fn_7100080a00(char* set, UnkPoolIter* it) {
    StringPoolSet* self = reinterpret_cast<StringPoolSet*>(set);
    u32 bucket;
    if (it->ref.set && reinterpret_cast<StringPoolSet*>(it->ref.set)->version == it->ref.version) {
        bucket = it->ref.bucket;
    } else {
        bucket = -1;
        it->prev = nullptr;
        it->ref.set = nullptr;
        it->node = nullptr;
        it->ref.bucket = -1;
    }
    char** slot = reinterpret_cast<char**>(fn_7100080824(&self->buckets, bucket));
    char* node = it->node;
    if (!node)
        return;
    char* prev = it->prev;
    u32& first = self->first_bucket;
    u32& count = self->buckets.count;
    char*& first_node = reinterpret_cast<char*&>(self->first_node);
    if (*slot == node) {
        *slot = reinterpret_cast<char*>(reinterpret_cast<StringPoolNode*>(node)->next);
        if (bucket == first) {
            for (u32 b = bucket; b < count && !*fn_7100080824(&self->buckets, b); b = ++first) {
            }
            if (node == first_node)
                first_node = first < count ? reinterpret_cast<char*>(*fn_7100080824(&self->buckets, first)) : nullptr;
        }
    }
    if (prev)
        reinterpret_cast<StringPoolNode*>(prev)->next = reinterpret_cast<StringPoolNode*>(node)->next;
    --self->node_count;
    CRntString_Destroy(&reinterpret_cast<StringPoolNode*>(node)->entry.string);
    self->node_allocator->Free(node);
    ++self->version;
}

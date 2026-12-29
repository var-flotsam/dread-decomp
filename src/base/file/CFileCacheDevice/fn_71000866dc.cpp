// Erase at an iterator of another hash set laid out as the string pool set, as fn_7100080a00
// (src/base/global/fn_7100080a00.cpp) does: here the node's link is at 0x10 and the node has
// nothing to destroy before it is freed (buckets through fn_7100086810): fn_71000866dc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/UnkFileCacheNode.h"
#include "base/file/UnkFileCacheSet.h"
#include "base/global/CRntVector.h"
#include "base/file/CFileCacheDevice.h"
#include "base/global/StringPoolInternals.h"

using base::global::UnkPoolIter;

void fn_71000866dc(char* set, UnkPoolIter* it) {
    UnkFileCacheSet* self = reinterpret_cast<UnkFileCacheSet*>(set);
    u32 bucket;
    if (it->ref.set && reinterpret_cast<UnkFileCacheSet*>(it->ref.set)->version == it->ref.version) {
        bucket = it->ref.bucket;
    } else {
        bucket = -1;
        it->prev = nullptr;
        it->ref.set = nullptr;
        it->node = nullptr;
        it->ref.bucket = -1;
    }
    char** slot = fn_7100086810(set, bucket);
    char* node = it->node;
    if (!node)
        return;
    char* prev = it->prev;
    u32& first = self->first_bucket;
    u32& count = self->buckets.count;
    char*& first_node = reinterpret_cast<char*&>(self->first_node);
    if (*slot == node) {
        *slot = reinterpret_cast<char*>(reinterpret_cast<UnkFileCacheNode*>(node)->next);
        if (bucket == first) {
            for (u32 b = bucket; b < count && !*fn_7100086810(set, b); b = ++first) {
            }
            if (node == first_node)
                first_node = first < count ? *fn_7100086810(set, first) : nullptr;
        }
    }
    if (prev)
        reinterpret_cast<UnkFileCacheNode*>(prev)->next = reinterpret_cast<UnkFileCacheNode*>(node)->next;
    --self->node_count;
    self->node_allocator->Free(node);
    ++self->version;
}

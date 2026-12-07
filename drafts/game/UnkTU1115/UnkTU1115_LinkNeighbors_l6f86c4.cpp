// Unit 1115: for every neighbour of an object's graph node, registers the neighbour's name and index
// on the object unless the (node, neighbour) name pair is already listed, in either order.
// Names and layouts are placeholders.
#include <algorithm>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkWorldGraphHolder;
struct UnkWorldGraphNodes;
struct UnkWorldGraphNode;
struct UnkRegObj_l6f8944;

void* CWorldGraph_GetNodeAt(UnkWorldGraphHolder* self, u32 index);
s32 CWorldGraph_GetNodeIndex(const UnkWorldGraphNodes* self, const UnkWorldGraphNode* node);
void fn_71006f8944(UnkRegObj_l6f8944* self, const base::global::CStrId* name, u32 id);

struct UnkGraphLink_l6f86c4 {
    void* vtable;  // 0x0
    CStrId name;   // 0x8
};

struct UnkGraphNode_l6f86c4 {
    void* vtable;                     // 0x0
    CStrId name;                      // 0x8
    u8 pad_0x10[0x10];
    UnkGraphLink_l6f86c4** links;     // 0x20
    u32 linkCount;                    // 0x28
};

struct UnkGraphOwner_l6f86c4 {
    u8 pad_0x0[0xc8];
    void* graph;  // 0xc8
};

struct UnkObject_l6f86c4 {
    void* vtable;  // 0x0
    u32 id;        // 0x8
    u8 pad_0xc[0x5c];
    UnkGraphOwner_l6f86c4* owner;  // 0x68
};

struct UnkStrIdPair_l6f86c4 {
    CStrId first;
    CStrId second;
};

struct UnkStrIdPairList_l6f86c4 {
    UnkStrIdPair_l6f86c4* data;
    u32 count;
};

void fn_71006f86c4(UnkObject_l6f86c4* self, const UnkStrIdPairList_l6f86c4* known) {
    auto* node = static_cast<UnkGraphNode_l6f86c4*>(
        CWorldGraph_GetNodeAt(static_cast<UnkWorldGraphHolder*>(self->owner->graph), self->id));
    std::for_each(node->links, node->links + node->linkCount, [&](UnkGraphLink_l6f86c4* link) {
        const CStrId& linkName = link->name;
        CStrId from = node->name;
        CStrId to = linkName;
        const UnkStrIdPair_l6f86c4* pairs = known->data;
        const UnkStrIdPair_l6f86c4* pairsEnd = pairs + known->count;
        const UnkStrIdPair_l6f86c4* found = std::find_if(pairs, pairsEnd, [&](UnkStrIdPair_l6f86c4 pair) {
            return (pair.first == from && pair.second == to) || (pair.first == to && pair.second == from);
        });
        if (found == pairsEnd) {
            u32 index = CWorldGraph_GetNodeIndex(static_cast<const UnkWorldGraphNodes*>(self->owner->graph),
                                                 reinterpret_cast<const UnkWorldGraphNode*>(link));
            fn_71006f8944(reinterpret_cast<UnkRegObj_l6f8944*>(self), &linkName, index);
        }
    });
}

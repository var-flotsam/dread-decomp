// Unit 1115: for every neighbour of an object's graph node, registers the neighbour's name and index
// on the object unless the (node, neighbour) name pair is already listed, in either order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

    UnkGraphLink_l6f86c4** begin() const { return links; }
    UnkGraphLink_l6f86c4** end() const { return links + linkCount; }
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

    const UnkStrIdPair_l6f86c4* begin() const { return data; }
    const UnkStrIdPair_l6f86c4* end() const { return data + count; }
};

template <class Iterator, class Function>
static inline void UnkForEachWhile(Iterator first, Iterator last, Function function) {
    for (; first != last; ++first) {
        if (!function(*first))
            break;
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006f86c4(UnkObject_l6f86c4* self, const UnkStrIdPairList_l6f86c4* known) {
    auto* node = static_cast<UnkGraphNode_l6f86c4*>(
        CWorldGraph_GetNodeAt(static_cast<UnkWorldGraphHolder*>(self->owner->graph), self->id));
    for (UnkGraphLink_l6f86c4* link : *node) {
        const CStrId& linkName = link->name;
        CStrId from = node->name;
        CStrId to = linkName;
        bool unknown = true;
        UnkForEachWhile(known->begin(), known->end(), [&](UnkStrIdPair_l6f86c4 pair) {
            if (pair.first == from && pair.second == to) {
                unknown = false;
                return false;
            }
            const bool differs = !(pair.first == to && pair.second == from);
            unknown &= differs;
            return differs;
        });
        if (unknown) {
            u32 index = CWorldGraph_GetNodeIndex(static_cast<const UnkWorldGraphNodes*>(self->owner->graph),
                                                 reinterpret_cast<const UnkWorldGraphNode*>(link));
            fn_71006f8944(reinterpret_cast<UnkRegObj_l6f8944*>(self), &linkName, index);
        }
    }
}

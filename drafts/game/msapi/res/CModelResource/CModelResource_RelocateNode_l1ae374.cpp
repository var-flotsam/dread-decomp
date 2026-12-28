// Unit 235 (msapi::res::CModelResource): moves a node's pointers from one block to another. The node's own
// two pointers go from `from` to `to`; the groups it holds (by its kind) are read where the block is now, and
// they, their leaves and the leaves' data are then moved to `to`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlockRelocation.h"
#include "types.h"

struct UnkRelocContext_l1ae374 {
    u8* current;  // where the block is while it is being moved
};

struct UnkRelocLeaf_l1ae374 {
    u8 pad_0x0[0x18];
    u8* field_0x18;
};

// The groups of leaves a node holds, one type for each member.
struct UnkRelocGroup0_l1ae374 {
    UnkRelocLeaf_l1ae374* leaves[2];
};

struct UnkRelocGroup1_l1ae374 {
    UnkRelocLeaf_l1ae374* leaves[1];
};

struct UnkRelocGroup2_l1ae374 {
    UnkRelocLeaf_l1ae374* leaves[2];
};

struct UnkRelocGroup3_l1ae374 {
    UnkRelocLeaf_l1ae374* leaves[4];
};

struct UnkRelocNode_l1ae374 {
    u8* field_0x0;
    u8* field_0x8;
    u32 kind;  // 0x10
    u8 pad_0x14[0x28 - 0x14];
    union {
        struct {
            UnkRelocGroup0_l1ae374* first;   // 0x28
            UnkRelocGroup1_l1ae374* second;  // 0x30
            UnkRelocGroup2_l1ae374* third;   // 0x38
        } kind0;
        struct {
            UnkRelocGroup3_l1ae374* group;  // 0x28
        } kind1;
    };
};

// Moves one leaf of a group. The group is read through its place in the node every time: storing a leaf
// could change it.
template <class Group>
static inline void RelocateLeaf(Group*& group, u32 index, u8* current, u8* from, u8* to) {
    if (!group->leaves[index])
        return;
    RebasePointer(group->leaves[index], from, current);
    RebasePointer(group->leaves[index]->field_0x18, from, to);
    RebasePointer(group->leaves[index], current, to);
}

static inline void RelocateGroup(UnkRelocGroup0_l1ae374*& group, u8* current, u8* from, u8* to) {
    if (!group)
        return;
    RebasePointer(group, from, current);
    RelocateLeaf(group, 0, current, from, to);
    RelocateLeaf(group, 1, current, from, to);
    RebasePointer(group, current, to);
}

static inline void RelocateGroup(UnkRelocGroup1_l1ae374*& group, u8* current, u8* from, u8* to) {
    if (!group)
        return;
    RebasePointer(group, from, current);
    RelocateLeaf(group, 0, current, from, to);
    RebasePointer(group, current, to);
}

static inline void RelocateGroup(UnkRelocGroup2_l1ae374*& group, u8* current, u8* from, u8* to) {
    if (!group)
        return;
    RebasePointer(group, from, current);
    RelocateLeaf(group, 0, current, from, to);
    RelocateLeaf(group, 1, current, from, to);
    RebasePointer(group, current, to);
}

static inline void RelocateGroup(UnkRelocGroup3_l1ae374*& group, u8* current, u8* from, u8* to) {
    if (!group)
        return;
    RebasePointer(group, from, current);
    RelocateLeaf(group, 0, current, from, to);
    RelocateLeaf(group, 1, current, from, to);
    RelocateLeaf(group, 2, current, from, to);
    RelocateLeaf(group, 3, current, from, to);
    RebasePointer(group, current, to);
}

void fn_71001ae374(UnkRelocContext_l1ae374* context, UnkRelocNode_l1ae374* node, u8* from, u8* to) {
    u8* const current = context->current;
    RebasePointer(node->field_0x0, from, to);
    RebasePointer(node->field_0x8, from, to);
    switch (node->kind) {
    case 0:
        RelocateGroup(node->kind0.first, current, from, to);
        RelocateGroup(node->kind0.second, current, from, to);
        RelocateGroup(node->kind0.third, current, from, to);
        break;
    case 1:
        RelocateGroup(node->kind1.group, current, from, to);
        break;
    }
}

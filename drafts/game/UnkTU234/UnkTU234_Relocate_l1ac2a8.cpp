// Unit 234: rebases a node tree's internal pointers after its storage moved
// from one base address to another. Names and layouts are placeholders.
#include "types.h"

struct UnkRelocNode {
    UnkRelocNode* field_0x0;
    UnkRelocNode* field_0x8;
};

struct UnkRelocTree {
    UnkRelocNode* field_0x0;
};

void fn_71001ac448(UnkRelocTree* tree, UnkRelocNode* node, char* from, char* to);

template <class T>
inline void RelocatePtr(T*& ptr, char* from, char* to) {
    if (from != to && ptr != nullptr)
        ptr = (T*)((char*)ptr + (to - from));
}

bool fn_71001ac2a8(UnkRelocTree* tree, char* from, char* to) {
    UnkRelocNode* root = tree->field_0x0;
    if (root == nullptr)
        return false;

    UnkRelocNode* node = root->field_0x8;
    while (node != nullptr) {
        node = (UnkRelocNode*)((char*)node + ((char*)root - from));
        UnkRelocNode* cur = node;
        RelocatePtr(cur->field_0x0, from, (char*)root);
        UnkRelocNode* child = cur->field_0x0;
        RelocatePtr(cur->field_0x0, (char*)root, to);
        node = cur->field_0x8;
        RelocatePtr(cur->field_0x8, from, to);
        fn_71001ac448(tree, child, from, to);
    }

    RelocatePtr(tree->field_0x0->field_0x8, from, to);
    return true;
}

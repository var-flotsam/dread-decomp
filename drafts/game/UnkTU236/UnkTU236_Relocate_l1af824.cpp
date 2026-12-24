// Unit 236: moves the pointers a typed node holds into a buffer from one base address to another.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkRelocLink {
    char* field_0x0;
    UnkRelocLink* next;
};

struct UnkRelocNode {
    u32 field_0x0;
    s32 kind;
};

// Kinds that wrap another node right after a 12-byte header.
struct UnkRelocNodeWide : UnkRelocNode {
    u32 field_0x8;
    UnkRelocNode inner;
};

// Kinds that wrap another node right after the 8-byte header.
struct UnkRelocNodeNarrow : UnkRelocNode {
    UnkRelocNode inner;
};

struct UnkRelocNodeData : UnkRelocNode {
    u64 field_0x8;
    char* field_0x10;
};

struct UnkRelocNodeList : UnkRelocNode {
    u64 field_0x8;
    char* field_0x10;
    UnkRelocLink* field_0x18;
};

template <typename T>
inline void RelocatePtr(T*& ptr, const char* oldBase, const char* newBase) {
    if (oldBase != newBase && ptr != nullptr)
        ptr = reinterpret_cast<T*>((newBase - oldBase) + reinterpret_cast<u64>(ptr));
}

void fn_71001af824(char** buffer, UnkRelocNode* node, const char* oldBase, const char* newBase) {
    switch (node->kind) {
    case 3:
        fn_71001af824(buffer, &static_cast<UnkRelocNodeNarrow*>(node)->inner, oldBase, newBase);
        return;
    case 2:
        fn_71001af824(buffer, &static_cast<UnkRelocNodeWide*>(node)->inner, oldBase, newBase);
        return;
    case 12: {
        UnkRelocNodeList* list = static_cast<UnkRelocNodeList*>(node);
        char* current = *buffer;
        RelocatePtr(list->field_0x10, oldBase, newBase);
        for (UnkRelocLink* link = list->field_0x18; link != nullptr;) {
            // The links still point into the buffer at its old address.
            UnkRelocLink* entry = link;
            RelocatePtr(entry, oldBase, current);
            RelocatePtr(entry->field_0x0, oldBase, newBase);
            link = entry->next;
            RelocatePtr(entry->next, oldBase, newBase);
        }
        RelocatePtr(list->field_0x18, oldBase, newBase);
        return;
    }
    case 13:
        RelocatePtr(static_cast<UnkRelocNodeData*>(node)->field_0x10, oldBase, newBase);
        return;
    default:
        return;
    }
}

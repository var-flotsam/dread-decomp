// Unit 236: moves the pointers a node holds into a buffer from one base address to another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRelocLink {
    char* field_0x0;
    UnkRelocLink* next;
};

struct UnkRelocNode {
    u32 field_0x0;
    s32 kind;
};

struct UnkRelocNodeWide : UnkRelocNode {
    u32 field_0x8;
    UnkRelocNode inner;
};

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

template <typename T>
inline T* Moved(T* ptr, const char* oldBase, const char* newBase) {
    if (oldBase != newBase && ptr != nullptr)
        return reinterpret_cast<T*>(reinterpret_cast<char*>(ptr) + (newBase - oldBase));
    return ptr;
}

void fn_71001af824(char** buffer, UnkRelocNode* node, const char* oldBase, const char* newBase) {
    switch (node->kind) {
    case 2:
    case 3:
        fn_71001af824(buffer, &static_cast<UnkRelocNodeNarrow*>(node)->inner, oldBase, newBase);
        return;
    case 13:
        fn_71001af824(buffer, &static_cast<UnkRelocNodeWide*>(node)->inner, oldBase, newBase);
        return;
    case 4: {
        UnkRelocNodeList* list = static_cast<UnkRelocNodeList*>(node);
        char* current = *buffer;
        RelocatePtr(list->field_0x10, oldBase, newBase);
        for (UnkRelocLink* link = list->field_0x18; link != nullptr;) {
            UnkRelocLink* entry = Moved(link, oldBase, current);
            RelocatePtr(entry->field_0x0, oldBase, newBase);
            link = entry->next;
            RelocatePtr(entry->next, oldBase, newBase);
        }
        RelocatePtr(list->field_0x18, oldBase, newBase);
        return;
    }
    case 6:
        RelocatePtr(static_cast<UnkRelocNodeData*>(node)->field_0x10, oldBase, newBase);
        return;
    default:
        return;
    }
}

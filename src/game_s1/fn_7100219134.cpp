// Destructors of node lists (count at 8, head and tail at 0x10/0x18, allocator at 0x20) whose
// nodes have destructors: each node is destroyed and freed, then the list is emptied.
// - fn_7100219134 (vtable unk_7101a202e0): nodes are an id and path pair (fn_710008d8e8), linked
//   through 0x10.
// - fn_710002e3f8 (unk_7101a1a070): nodes are a string (fn_710007ecd4), linked through 0x30.
// - fn_7100103cb8 (unk_7101a1bcf0): nodes run fn_710007ed40 and then the string destructor,
//   linked through 0x148.
// Also the clear of such a list with plain nodes (fn_710023fe88). fn_71011aaf80 is a relative.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkNodeOwner.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "game/CChozoCommanderKiGrabAttack.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

extern char unk_7101a202e0[];
extern char unk_7101a1a070[];
extern char unk_7101a1bcf0[];

using UnkNodeList_7100219134 = base::UnkVtableList<char>;

template <char* Vtable, u32 Next, void (*DestroyNode)(char*), class List = UnkNodeList_7100219134>
static inline void DestroyList(List* self) {
    self->vtable = Vtable + 0x10;
    for (char* n = self->head; n;) {
        char* next = *reinterpret_cast<char**>(n + Next);
        DestroyNode(n);
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}

// A node that is an id and path pair.
static inline void DestroyNode_7100219134(char* node) { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(node)); }

// A node that is a string (base/global/CRntString.h).
static inline void DestroyNode_710002e3f8(char* node) { CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(node)); }

static inline void DestroyNode_7100103cb8(char* node) {
    auto* str = reinterpret_cast<base::global::CRntString*>(node);
    CRntString_Clear(str);
    CRntString_Destroy(str);
}

void fn_7100219134(UnkNodeList_7100219134* self) { DestroyList<unk_7101a202e0, 0x10, DestroyNode_7100219134>(self); }

void fn_710002e3f8(UnkNodeList_7100219134* self) { DestroyList<unk_7101a1a070, 0x30, DestroyNode_710002e3f8>(self); }

void fn_7100103cb8(UnkNodeList_7100219134* self) {
    DestroyList<unk_7101a1bcf0, 0x148, DestroyNode_7100103cb8>(self);
}

// Clearing a list of plain nodes (linked through 8): fn_710023fe88.
void fn_710023fe88(UnkNodeList_7100219134* self) {
    for (auto* n = reinterpret_cast<UnkListNode<8>*>(self->head); n;) {
        UnkListNode<8>* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}

// Identical copies: fn_7100d82e8c, fn_71011d2a74.
void fn_7100d82e8c(UnkNodeList_7100219134* self) {
    for (auto* n = reinterpret_cast<UnkListNode<8>*>(self->head); n;) {
        UnkListNode<8>* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}
void fn_71011d2a74(UnkNodeList_7100219134* self) {
    for (auto* n = reinterpret_cast<UnkListNode<8>*>(self->head); n;) {
        UnkListNode<8>* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}

// The same destructor in three other units, for lists linked through 0x88, 0x120 and 0x20, with their
// own vtables and node destructors.
#include "base/UnkEmptyDtorElem.h"

extern char unk_7101a6f558[];
extern char unk_7101aa4fb0[];
extern char unk_7101cb2618[];

static inline void DestroyNode_7100790f50(char* node) { fn_7100431cec(node); }
static inline void DestroyNode_7100c75d5c(char* node) { fn_7100d62bd8(node); }
static inline void DestroyNode_7101115e70(char* node) { fn_71002874dc(node); }

void fn_7100790f50(UnkNodeList_7100219134* self) { DestroyList<unk_7101a6f558, 0x88, DestroyNode_7100790f50>(self); }

void fn_7100c75d5c(UnkNodeList_7100219134* self) { DestroyList<unk_7101aa4fb0, 0x120, DestroyNode_7100c75d5c>(self); }

void fn_7101115e70(UnkNodeList_7100219134* self) { DestroyList<unk_7101cb2618, 0x20, DestroyNode_7101115e70>(self); }

// The same for lists with a word between the tail and the allocator (at 0x28): strings linked through
// 0x30 (fn_7100b6fe14) and nodes destroyed by fn_7100fde6c4 linked through 0x60 (fn_7100fde39c).
struct UnkNodeList28 {
    char* vtable;
    u32 count;
    char* head;
    char* tail;
    u64 field_0x20;
    base::IAllocator* allocator;
};

extern char unk_7101a9e948[];
extern char unk_7101cac270[];
struct UnkNode_0x68;

static inline void DestroyNode_7100fde39c(char* node) { fn_7100fde6c4(reinterpret_cast<UnkNode_0x68*>(node)); }

void fn_7100b6fe14(UnkNodeList28* self) {
    DestroyList<unk_7101a9e948, 0x30, DestroyNode_710002e3f8, UnkNodeList28>(self);
}

void fn_7100fde39c(UnkNodeList28* self) {
    DestroyList<unk_7101cac270, 0x60, DestroyNode_7100fde39c, UnkNodeList28>(self);
}

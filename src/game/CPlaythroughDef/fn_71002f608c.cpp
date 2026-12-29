// Destructor of a node list (count at 8, head and tail at 0x10/0x18, allocator at 0x20) whose nodes
// run fn_710007ed40 and then the string destructor (as in fn_7100103cb8,
// src/game_s1/fn_7100219134.cpp), linked through 0x68, with vtable unk_7101a222c8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "types.h"
#include "base/UnkNodeOwner.h"
#include "base/UnkVtableList.h"

extern char unk_7101a222c8[];

using UnkNodeList_71002f608c = base::UnkVtableList<char>;

template <char* Vtable, u32 Next>
inline void DestroyStrList(UnkNodeList_71002f608c* self) {
    self->vtable = Vtable + 0x10;
    for (auto* n = reinterpret_cast<UnkListNode<Next>*>(self->head); n;) {
        UnkListNode<Next>* next = n->next;
        auto* str = reinterpret_cast<base::global::CRntString*>(n);
        CRntString_Clear(str);
        CRntString_Destroy(str);
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}

void fn_71002f608c(UnkNodeList_71002f608c* self) {
    DestroyStrList<unk_7101a222c8, 0x68>(self);
}

// The base-part destructors of the string lists of the CCharClassFrozenAsPlatformComponent and
// CMeleeComponent units (base/UnkNodeOwner.h has their derived parts), linked through 0xc8 and 0x88.
extern char unk_7101a74478[];
extern char unk_7101a838e8[];

void fn_71007fd4c8(UnkNodeList_71002f608c* self) {
    DestroyStrList<unk_7101a74478, 0xc8>(self);
}

void fn_7100932010(UnkNodeList_71002f608c* self) {
    DestroyStrList<unk_7101a838e8, 0x88>(self);
}

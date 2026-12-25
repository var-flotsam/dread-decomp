// CFactionComponent's destructor: takes the component out of its faction's list (by its kind at +0x70, as
// CFactionComponent_Register_ovb0139.cpp adds it) and out of the list of all, destroys its name and runs the
// component base's destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/CFactionComponent.h"
#include "game/UnkComponent.h"
#include "types.h"

using base::global::CRntString;
using UnkFactionNode_l138dc0 = UnkFactionList_ovb0139::Node;

extern char g_unk_7101cb2ee0[];  // CFactionComponent's vtable

struct UnkFactionComponent_l138dc0 {
    char* vtable;
    u8 pad_0x8[0x38];
    CRntString name;  // 0x40
    s32 kind;         // 0x70
};
static_assert(__builtin_offsetof(UnkFactionComponent_l138dc0, kind) == 0x70, "layout");

// Takes `obj` out of the list if it is there.
static inline void Remove(UnkFactionList_ovb0139* list, UnkFactionComponent_l138dc0* obj) {
    UnkFactionNode_l138dc0* node = list->head;
    for (; node; node = node->next) {
        if (node->value == reinterpret_cast<u64>(obj))
            break;
    }
    if (!node)
        return;
    UnkFactionNode_l138dc0* prev = nullptr;
    UnkFactionNode_l138dc0* cur = list->head;
    UnkFactionNode_l138dc0* next;
    UnkFactionNode_l138dc0* last = nullptr;
    for (;;) {
        if (!cur)
            return;
        prev = last;
        next = cur->next;
        if (cur == node)
            break;
        last = cur;
        cur = next;
    }
    if (prev) {
        prev->next = next;
        if (list->tail == node)
            list->tail = prev;
    } else {
        list->head = next;
    }
    if (--list->count == 0) {
        list->head = nullptr;
        list->tail = nullptr;
    }
    list->allocator->Free(node);
}

void fn_7101138dc0(UnkFactionComponent_l138dc0* self) {
    self->vtable = g_unk_7101cb2ee0 + 0x10;
    s32 kind = self->kind;
    if (kind != 0 && kind <= 7) {
        switch (kind) {
        case 1:
            Remove(&g_unk_7172a08ad8, self);
            break;
        case 2:
            Remove(&g_unk_7172a08b48, self);
            break;
        case 4:
            Remove(&g_unk_7172a08bb8, self);
            break;
        }
        Remove(&g_unk_7172a08c28, self);
    }
    self->name.~CRntString();
    fn_71010c4194(reinterpret_cast<UnkBaseComponent*>(self));
}

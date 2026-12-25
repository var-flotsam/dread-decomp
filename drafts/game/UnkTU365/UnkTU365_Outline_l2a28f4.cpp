// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): joins two outlines into a new one, walking
// each from a start index, then drops both source outlines from the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutline.h"
#include "types.h"

struct UnkSubNode_l2a28f4 {
    u8 pad_0x0[0x10];
    UnkSubNode_l2a28f4* next;  // 0x10
};

struct UnkOutlineEntry_l2a28f4 {
    UnkTileOutline outline;                              // 0x0
    base::UnkVtableList<UnkSubNode_l2a28f4> links;       // 0x48
    s32 field_0x78;

    UnkOutlineEntry_l2a28f4() {
        links.vtable = g_unk_7101a20f00 + 0x10;
        links.count = 0;
        links.head = nullptr;
        links.tail = nullptr;
        links.allocator = GetDefaultAllocator();
        links.flags = 0x13;
        field_0x78 = -1;
    }
    ~UnkOutlineEntry_l2a28f4() {
        links.vtable = g_unk_7101a20f00 + 0x10;
        links.Clear();
    }
};
static_assert(sizeof(UnkOutlineEntry_l2a28f4) == 0x80, "UnkOutlineEntry_l2a28f4 layout");

struct UnkOutlineNode_l2a28f4 {
    UnkOutlineEntry_l2a28f4* entry;  // 0x0
    UnkOutlineNode_l2a28f4* next;    // 0x8
};

using UnkOutlineList_l2a28f4 = base::UnkVtableList<UnkOutlineNode_l2a28f4>;

struct UnkOutlineCursor_l2a28f4 {
    UnkOutlineEntry_l2a28f4* entry;  // 0x0
    u32 index;                       // 0x8
};

struct UnkGenContext_l2a28f4;

void fn_71002a2dc8(UnkNoArg, UnkOutlineCursor_l2a28f4* cursor, UnkOutlineEntry_l2a28f4* entry, u32 index,
                   UnkGenContext_l2a28f4* context, s32* state, UnkOutlineEntry_l2a28f4* out);

// Unlinks `node` and frees it; returns the node after it, or null when it is not in the list.
inline UnkOutlineNode_l2a28f4* Erase(UnkOutlineList_l2a28f4* list, UnkOutlineNode_l2a28f4* node) {
    UnkOutlineNode_l2a28f4* prev = nullptr;
    for (UnkOutlineNode_l2a28f4* cur = list->head; cur;) {
        UnkOutlineNode_l2a28f4* next = cur->next;
        if (cur == node) {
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
            return next;
        }
        prev = cur;
        cur = next;
    }
    return nullptr;
}

void fn_71002a28f4(UnkNoArg, UnkOutlineEntry_l2a28f4* a, u32 a_index, UnkOutlineEntry_l2a28f4* b, u32 b_index,
                   UnkOutlineList_l2a28f4* list, UnkGenContext_l2a28f4* context) {
    UnkOutlineCursor_l2a28f4 cursor_a = {a, a_index};
    UnkOutlineCursor_l2a28f4 cursor_b = {b, b_index};

    UnkOutlineEntry_l2a28f4* out =
        new (AllocateObject(sizeof(UnkOutlineEntry_l2a28f4), 4)) UnkOutlineEntry_l2a28f4();
    fn_7100119f98(&out->outline, true);

    auto* node = static_cast<UnkOutlineNode_l2a28f4*>(
        list->allocator->Allocate(sizeof(UnkOutlineNode_l2a28f4), 8, list->flags));
    if (node) {
        node->entry = out;
        node->next = nullptr;
        list->PushBack(node);
    }

    s32 state = -1;
    for (u32 i = 0; i < a_index; ++i)
        fn_71002a2dc8(UnkNoArg(), &cursor_a, a, i, context, &state, out);
    for (u32 i = b_index + (state >= 0 ? 1 : 0); i < b->outline.points.count; ++i)
        fn_71002a2dc8(UnkNoArg(), &cursor_b, b, i, context, &state, out);
    for (u32 i = 0; i < b_index; ++i)
        fn_71002a2dc8(UnkNoArg(), &cursor_b, b, i, context, &state, out);
    for (u32 i = a_index + 1; i < a->outline.points.count - 1; ++i)
        fn_71002a2dc8(UnkNoArg(), &cursor_a, a, i, context, &state, out);
    fn_71002a2dc8(UnkNoArg(), &cursor_a, a, a->outline.points.count - 1, context, &state, out);
    fn_71002a2dc8(UnkNoArg(), &cursor_a, a, 0, context, &state, out);

    for (UnkOutlineNode_l2a28f4* n = list->head; n;) {
        UnkOutlineNode_l2a28f4* next;
        if (a == n->entry) {
            delete a;
            next = Erase(list, n);
            a = nullptr;
        } else if (b == n->entry) {
            delete b;
            next = Erase(list, n);
            b = nullptr;
        } else {
            next = n->next;
        }
        n = next;
    }
}

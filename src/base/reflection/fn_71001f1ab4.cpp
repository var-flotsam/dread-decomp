// Unit base::reflection: looks an item up in a sorted list of scene group items with a cursor; unless the
// item is already there, passes the flag on to it (fn_71001f9e34).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "engine/UnkSceneGroupItem.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkSceneGroupItems {
    UnkSceneGroupItem* data;
    u32 size;
};

struct UnkSceneGroupItemCursor {
    UnkScene* scene;
    u8 pad_0x8[8];
    bool flag;
    u8 pad_0x11[7];
    UnkSceneGroupItems* items;
    u32 count;
    u32 cursor;
};

template <class I>
static UnkSceneGroupItem* At(UnkSceneGroupItems* v, I i) {
    if (v->size <= i)
        __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
    return &v->data[i];
}

void fn_71001f1ab4(UnkSceneGroupItemCursor* self, const UnkSceneGroupItem* item) {
    s32 kind = item->field_0x10;
    u64 order = item->field_0x8;
    self->cursor = 0;
    u64 i = 0;
    UnkSceneGroupItems* items = self->items;
    while (i < self->count) {
        const UnkSceneGroupItem* e = At(items, i);
        if (e->field_0x10 < kind || (e->field_0x10 == kind && e->field_0x8 < order)) {
            ++i;
            self->cursor = i;
            continue;
        }
        e = At(items, self->cursor);
        if (e && e->field_0x10 == item->field_0x10 && e->field_0x0 == item->field_0x0)
            return;
        break;
    }
    fn_71001f9e34(item, self->scene, self->flag);
}

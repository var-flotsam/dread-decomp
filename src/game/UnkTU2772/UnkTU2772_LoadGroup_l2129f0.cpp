// nn::atk-ish unit 2772: loads every item of a group listed in a bank's data (as wave indices or whole files).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkInfo_b0150.h"
#include "game/UnkAtkLoader.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkGroupEntry_b0150 {
    u32 id;     // 0x0
    u32 index;  // 0x4
};

struct UnkAtkGroup_b0150 {
    u32 count;  // 0x0
    UnkAtkGroupEntry_b0150 entries[1];  // 0x4
};

struct UnkAtkCursor_b0150 {
    u8 pad_0x0[0x18];
};

struct UnkAtkHeap_b0150;

// Loads one item: a wave index of a bank, or a whole file.
inline bool LoadGroupItem(UnkAtkLoader* self, u32 id, u32 index, void* heap) {
    UnkAtkInfo_b0150 info;
    info.field_0x0 = -1;
    info.flag = 0;
    if (fn_7101206ed4(self->archive, id, &info)) {
        if (info.flag) {
            if (fn_7101211e48(self, id, index, (UnkAtkHeap_b0150*)heap, nullptr))
                return true;
        } else {
            if (fn_7101211d30(self, fn_71012069f8(self->archive, id), heap, nullptr, 1))
                return true;
        }
    }
    return false;
}

bool fn_71012129f0(UnkAtkLoader* self, void* data, void* heap) {
    if (!data)
        return false;
    UnkAtkCursor_b0150 cursor;
    fn_7101215788(&cursor, data);
    UnkAtkGroup_b0150* group = fn_7101215a38(&cursor);
    if (!group)
        return false;
    for (u64 i = 0; i < group->count; ++i) {
        if (!LoadGroupItem(self, group->entries[i].id, group->entries[i].index, heap))
            return false;
    }
    return true;
}

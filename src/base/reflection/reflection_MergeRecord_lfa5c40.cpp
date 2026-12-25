// base::reflection's unit (tools/tu_map.py, unit 2610): merges one 0xd0-byte record (the one fn_7100fa45a4 builds)
// into another. The kind id and two flags are always copied; when the kind is the id table's default kind (+0xd80)
// every field is copied, otherwise only those the source sets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResPathVec.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// Each list is assigned through its own out-of-line copy-assignment.
struct UnkIdList_lfa5c40 {
    void* data;
    u32 count;
    u8 pad_0xc[0x1c];
    UnkIdList_lfa5c40& operator=(const UnkIdList_lfa5c40& other) {
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(this), reinterpret_cast<const UnkStruct_0x28*>(&other));
        return *this;
    }
};

struct UnkPathList_lfa5c40 {
    void* data;
    u32 count;
    u8 pad_0xc[0x1c];
    UnkPathList_lfa5c40& operator=(const UnkPathList_lfa5c40& other) {
        fn_71000d0958(reinterpret_cast<UnkResPathVec*>(this), reinterpret_cast<const UnkResPathVec*>(&other));
        return *this;
    }
};

// The kinds of the nine ids. The table fn_7100fab4a0 walks (g_unk_710164c28c) holds the same values.
static const u32 kIdKinds[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};

struct UnkRecord_lfa5c40 {
    u8 pad_0x0[0x18];
    CStrId kind;
    CFilePathStrId path;
    CStrId field_0x28;
    CStrId ids[9];  // 0x30
    UnkIdList_lfa5c40 field_0x78;
    UnkPathList_lfa5c40 field_0xa0;
    f32 field_0xc8;  // -1 by default (fn_7100fa45a4)
    bool field_0xcc;
    bool field_0xcd;
};
static_assert(__builtin_offsetof(UnkRecord_lfa5c40, field_0xcd) == 0xcd, "layout");

inline bool IsEmpty_7100fa5c40(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

inline bool IsEmpty_7100fa5c40(const CFilePathStrId& id) {
    return id.data == &g_file_path_pool->empty;
}

void fn_7100fa5c40(void* self, void* arg) {
    UnkRecord_lfa5c40* to = static_cast<UnkRecord_lfa5c40*>(self);
    const UnkRecord_lfa5c40* from = static_cast<const UnkRecord_lfa5c40*>(arg);
    if (to == from)
        return;

    bool all = from->kind == GameManagerIdTable().field_0xd80;
    to->kind = from->kind;
    to->field_0xcd = from->field_0xcd;

    for (u32 i = 0; i < 9; ++i) {
        u32 kind = kIdKinds[i];
        if (all || !IsEmpty_7100fa5c40(from->ids[kind]))
            to->ids[kind] = from->ids[kind];
    }
    if (all || from->field_0x78.count != 0)
        to->field_0x78 = from->field_0x78;
    if (all || !IsEmpty_7100fa5c40(from->field_0x28))
        to->field_0x28 = from->field_0x28;
    if (all || from->field_0xa0.count != 0)
        to->field_0xa0 = from->field_0xa0;
    if (!IsEmpty_7100fa5c40(from->path))
        to->path = from->path;
    if (from->field_0xc8 > 0.0f)
        to->field_0xc8 = from->field_0xc8;
    to->field_0xcc = from->field_0xcc;
}

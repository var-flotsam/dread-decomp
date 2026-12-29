#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

// A file-path entry: the id and a word.
struct UnkFXPathRecord_l04fae4 {
    base::UnkPooledStrId<g_file_path_pool> id;
    u64 field_0x8;

    UnkFXPathRecord_l04fae4(const UnkFXPathRecord_l04fae4& other) : id(other.id), field_0x8(other.field_0x8) {}
    UnkFXPathRecord_l04fae4(UnkFXPathRecord_l04fae4&& other)
        : id(static_cast<base::UnkPooledStrId<g_file_path_pool>&&>(other.id)), field_0x8(other.field_0x8) {}
};
static_assert(sizeof(UnkFXPathRecord_l04fae4) == 0x10);

// The array of the CFXPool::CDefinition unit that fn_710104fae4 and fn_710104fc9c insert into.
struct UnkFXPathRecordArray_l04fae4 {
    UnkFXPathRecord_l04fae4* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;
};

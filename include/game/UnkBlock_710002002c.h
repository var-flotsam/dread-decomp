#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU27.h"
#include "types.h"

// A registry entry (fn_710002002c takes it), built inline with the default id, the default path and the two default
// callbacks. UnkEntry_7100d92158 (game/UnkEntry_7100d92158.h) is the same, built out of line.
struct UnkBlock_710002002c {
    const void* field_0x0;
    void* field_0x8;
    base::global::CStrId id;                // 0x10
    base::global::CFilePathStrId path;      // 0x18
    base::global::CFilePathStrId path_0x20;
    void* field_0x28;
    void (*field_0x30)(void* context, void* arg);
    void* field_0x38;
    void (*field_0x40)(void* context, void* arg);

    UnkBlock_710002002c(const void* a, void* b)
        : field_0x0(a), field_0x8(b), id(g_empty_str_id), path(g_empty_file_path_id), field_0x28(nullptr),
          field_0x30(fn_71000204c4), field_0x38(nullptr), field_0x40(fn_71000204cc) {}
};
static_assert(sizeof(UnkBlock_710002002c) == 0x48, "layout");

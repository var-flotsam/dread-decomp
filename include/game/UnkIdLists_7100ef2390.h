#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkPooledId.h"
#include "types.h"

// Six id lists: two of string ids and four of file path ids (their pools say which). UnkIdSet (game/UnkIdSet.h) is
// another view.
struct UnkIdLists_7100ef2390 {
    base::global::CRntVector<UnkPooledId<&g_string_pool>> field_0x0;
    base::global::CRntVector<UnkPooledId<&g_string_pool>> field_0x28;
    base::global::CRntVector<UnkPooledId<&g_file_path_pool>> field_0x50;
    base::global::CRntVector<UnkPooledId<&g_file_path_pool>> field_0x78;
    base::global::CRntVector<UnkPooledId<&g_file_path_pool>> field_0xa0;
    base::global::CRntVector<UnkPooledId<&g_file_path_pool>> field_0xc8;
};
static_assert(sizeof(UnkIdLists_7100ef2390) == 0xf0, "UnkIdLists_7100ef2390 layout");

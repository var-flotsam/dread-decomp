#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "types.h"

// The file path of a string id's text (its use count at +0x44 goes up first).
struct UnkStreamRequestPath {
    using Member = base::UnkStrIdMemberOf<g_file_path_pool>;

    base::global::StringPoolEntry* data;

    explicit UnkStreamRequestPath(const base::global::CStrId& id) {
        base::global::StringPoolEntry* entry = id.data;
        ++entry->reads;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->string, true);
    }
    ~UnkStreamRequestPath() { reinterpret_cast<Member*>(this)->~Member(); }
    void operator=(const Member& other) { *reinterpret_cast<Member*>(this) = other; }
};

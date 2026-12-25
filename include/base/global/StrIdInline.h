#pragma once

// The string-id constructors that take the tag StrIdInline (base/global/CStrId.h), defined inline: StrIdBase's,
// CStrId's and CFilePathStrId's. Their classes declare them; only the code that calls one includes this header.
//
// The original inlines the constructor from a C string in a few places only (a few base library reflection
// getters and default values, CVariable's and the sound system's initialisation, the host arguments, the Lua
// path ids, ids built empty), with the string's length folded where it is a literal; elsewhere game code calls
// it out of line (fn_71000003d4, fn_71000166c8). The always_inline attribute is what makes those few sites
// inline it: without it the inliner's cost is over its threshold at every literal or runtime string, the null
// string sites are at or just under it, and a definition inline in the header would also emit the out-of-line
// copy in every object that uses it. So the attribute steers the compiler, and each function that calls one of
// these is counted as steered (tools/fakematch.py, kind `inlining`, by the tag).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base::global {

// The constructor of fn_71000003d4, inline.
__attribute__((always_inline)) inline StrIdBase::StrIdBase(StrIdInline, const char* str, bool flag) {
    data = nullptr;
    if (!g_string_pool)
        EnsureStringPool();
    if (str) {
        u64 length = __builtin_strlen(str);
        if (length) {
            u64 hash = StringCrc64(str, length);
            data = StringPool_Find(g_string_pool, hash);
            if (data)
                ++data->ref_count;
            else
                data = StringPool_Insert(g_string_pool, hash, str, length, flag);
        }
    }
    if (!data)
        data = &g_string_pool->empty;
}

// Not inherited: an inheriting constructor wouldn't be inlined.
__attribute__((always_inline)) inline CStrId::CStrId(StrIdInline tag, const char* str, bool flag)
    : StrIdBase(tag, str, flag) {}

// The constructor of fn_71000166c8, inline, on the file-path pool (reflected default values inline it for the
// empty path, so only the pool check and the empty id remain).
__attribute__((always_inline)) inline CFilePathStrId::CFilePathStrId(StrIdInline, const char* str, bool flag) {
    data = nullptr;
    if (!g_file_path_pool)
        EnsureFilePathPool();
    if (str) {
        u64 length = __builtin_strlen(str);
        if (length) {
            u64 hash = StringCrc64(str, length);
            data = StringPool_Find(g_file_path_pool, hash);
            if (data)
                ++data->ref_count;
            else
                data = StringPool_Insert(g_file_path_pool, hash, str, length, flag);
        }
    }
    if (!data)
        data = &g_file_path_pool->empty;
}

}  // namespace base::global

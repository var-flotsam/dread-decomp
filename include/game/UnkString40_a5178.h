#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

// A string on 0x40 bytes of inline storage.
struct UnkString40_a5178 : UnkBufferString<0x40, g_inline_string_64_allocator_vtable> {
    explicit UnkString40_a5178(const char* str) : UnkBufferString(str) {}
    // The first `length` characters of `str`.
    UnkString40_a5178(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
    explicit UnkString40_a5178(const base::global::CRntString& str) { CRntString_Assign(Str(), &str); }
};

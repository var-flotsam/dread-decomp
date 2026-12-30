#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

// A string on 0x80 bytes of inline storage.
struct UnkString80_l471920 : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkString80_l471920(const char* str) : UnkBufferString(str) {}
    // The first `length` characters of `str`.
    UnkString80_l471920(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
    explicit UnkString80_l471920(const base::global::CRntString& str) { CRntString_Assign(Str(), &str); }
};

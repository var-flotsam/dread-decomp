#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"

// A name built from a string id (fn_710007eb6c).
struct UnkAnimNameText : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    explicit UnkAnimNameText(const base::global::CStrId* id) { CRntString_AssignStrId(Str(), id); }
};

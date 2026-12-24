#pragma once

// Two storage types of the units' static initialisers (src/game_5821e4/UnkStaticInit.h has the helpers that
// build them): the header ids most units repeat, and a file path id's storage. Here so that a unit's statics
// layout can live in a header. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

namespace unk_static_init {

// The header statics most units repeat: 6 and the ids "binaries" and "sources"
// (src/game_s7/UnkStaticInitS7.h has the other layouts).
struct HeaderIds {
    u32 field_0x0;
    base::global::StrIdBase field_0x8;
    base::global::StrIdBase field_0x10;
};

// Storage of a file path id (its destructor is passed to __cxa_atexit separately).
struct UnkFilePathStrIdBase {
    base::global::StringPoolEntry* data;
};

}  // namespace unk_static_init

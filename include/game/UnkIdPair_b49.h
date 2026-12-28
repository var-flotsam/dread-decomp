#pragma once

// UnkIdPair_b49: a pair of string ids that fn_7100a8f34c fills in (the map menu's queries). Its constructor
// is out of line (fn_7100a8e07c, both ids the empty string); the second id is released in two steps
// (CStrId::Reset), then the first by its destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU1600.h"
#include "types.h"

struct UnkIdPair_7100a8e07c;

struct UnkIdPair_b49 {
    union {
        base::global::CStrId first;
    };
    union {
        base::global::CStrId second;
    };

    UnkIdPair_b49() { fn_7100a8e07c(reinterpret_cast<UnkIdPair_7100a8e07c*>(this)); }
    ~UnkIdPair_b49() {
        second.Reset();
        first.~CStrId();
    }
};

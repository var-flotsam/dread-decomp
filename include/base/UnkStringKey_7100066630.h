#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

// The key fn_7100066630 gives for a string, with a user-written copy.
struct UnkStringKey_7100066630 {
    u64 value;
    UnkStringKey_7100066630(const base::global::CRntString& name) { fn_7100066630(&value, &name); }
    UnkStringKey_7100066630(const UnkStringKey_7100066630& other) : value(other.value) {}
};

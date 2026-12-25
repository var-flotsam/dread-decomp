// Copies of fn_7100d78378 (src/game_aca57c/fn_7100d78378.cpp), which the binary
// repeats at other addresses: fn_7100232f18.
// An object's weak handle, created on first use, and a setter making the weak reference at 0x398
// refer to another object's handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU341.h"
#include "game/UnkWeakRef398.h"
#include "game_s2/WeakHandle.h"

WeakHandle* fn_7100232f18(UnkWeakTarget* self) { return GetWeakHandle(self); }


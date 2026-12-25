// Copies of fn_7100316018 (src/game/CAbilityGhostAura/fn_7100316018.cpp), which the binary
// repeats at other addresses: fn_710082efe8, fn_71006f552c, fn_71006f5630.
// Makes the slot `out` refer to the weak handle of `self` (created on first use), releasing what it
// referred to before.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAINavigationComponent.h"
#include "game_s2/WeakHandle.h"

void fn_710082efe8(UnkWeakTarget* self, WeakHandle** out) {
    AssignRef(out, GetWeakHandle(self));
}

void fn_71006f552c(UnkWeakTarget* self, WeakHandle** out) {
    AssignRef(out, GetWeakHandle(self));
}

void fn_71006f5630(UnkWeakTarget* self, WeakHandle** out) {
    AssignRef(out, GetWeakHandle(self));
}


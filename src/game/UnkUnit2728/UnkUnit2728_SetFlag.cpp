// Unit 2728: sets the flag at +0x38 and, when it changes, tells the game manager's object at +0x2278
// (its +0x10) through fn_7100b8534c (set) or fn_7100b8538c (clear).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CSubtitleComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerMembers.h"
#include "game/UnkUnit2728.h"
#include "types.h"
struct UnkUnit2728Target;
void fn_7100b8534c(UnkUnit2728Target* target);
void fn_7101192b48(UnkUnit2728* self, bool flag) {
    if (self->flag == flag)
        return;
    UnkCompositionRef_l187644* holder = reinterpret_cast<UnkGameManagerMembers*>(g_unk_7101d47310)->subtitles;
    if (holder && holder->target) {
        UnkUnit2728Target* target = reinterpret_cast<UnkUnit2728Target*>(holder->target);
        if (flag)
            fn_7100b8534c(target);
        else
            fn_7100b8538c(target);
    }
    self->flag = flag;
}

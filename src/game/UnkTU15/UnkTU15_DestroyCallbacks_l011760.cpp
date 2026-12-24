// UnkTU15: static destructor, destroys a global array of two std::function curve callbacks, last first.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkCurveCallbacks.h"

void fn_7100011760() {
    UnkCurveCallback* it = &g_unk_7101d4d0f0[2];
    do {
        --it;
        it->~function();
    } while (it != &g_unk_7101d4d0f0[0]);
}

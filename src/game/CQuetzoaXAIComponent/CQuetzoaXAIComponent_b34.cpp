// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkQuetzoaXAI_ovb0134.h"
#include "types.h"

// Sets the flag at 0x14bc8 and clears the value at 0x14bcc when the flag changes.
void fn_71006407e0(char* self, bool value) {
    UnkQuetzoaXAI_ovb0134* t = reinterpret_cast<UnkQuetzoaXAI_ovb0134*>(self);
    if (t->blocked != value) {
        t->blocked = value;
        t->value = 0.0f;
    }
}

// UnkTU33: exit-time destructor of the unit's global of five callbacks (the fifth, then an array of four,
// last first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "game/UnkMultiObj_0xe8.h"
#include "game/UnkTU33.h"
#include "types.h"

void fn_7100027780(void*) {
    using Callback = std::function<void()>;
    Callback* callbacks = reinterpret_cast<Callback*>(&g_unk_7101d4ee20);
    callbacks[4].~Callback();
    for (int i = 4; i-- > 0;)
        callbacks[i].~Callback();
}

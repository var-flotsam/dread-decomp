// UnkTU259 unit: when the flag at +0x3183668 equals fn_71001598f0's result, flips it and restarts the
// counter at +0x317aa68 at 20; returns that result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderTargetA1.h"
#include "game/UnkTU259.h"
#include "types.h"

bool fn_71001598f0();

static inline bool IsFlagSet(const UnkRenderTargetA1* target) {
    return target->field_0x3183668;
}

bool fn_71001cb51c(UnkRenderTargetA1* target) {
    bool active = fn_71001598f0();
    // Read twice: only then do the two tests below compile as in the original.
    bool was_set = target->field_0x3183668;
    bool flag = IsFlagSet(target);
    if (!active && !flag) {
        flag = true;
    } else {
        if (!was_set || !active)
            return active;
        flag = false;
    }
    target->field_0x3183668 = flag;
    target->field_0x317aa68 = 20;
    return active;
}

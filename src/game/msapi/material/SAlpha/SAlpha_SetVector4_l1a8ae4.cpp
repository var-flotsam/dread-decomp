// Unit msapi::material::SAlpha: finds a parameter by id (own ones first, then each entry's) and copies
// up to 16 bytes into its data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "game/msapi/material/UnkMaterial_71001a883c.h"
#include "game/msapi/material/UnkSAlphaParam.h"
#include "types.h"

bool fn_71001a8ae4(void* target, const u64* name, const f32* value) {
    UnkSAlphaParam* param = static_cast<UnkMaterial_71001a883c*>(target)->FindParam(*name);
    if (!param)
        return false;
    s32 size = param->Size();
    if (size >= 16)
        size = 16;
    memcpy(param->data, value, size);
    return true;
}

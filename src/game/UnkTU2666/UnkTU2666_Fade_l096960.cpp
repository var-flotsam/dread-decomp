// UnkTU2666 (lua bindings): reads three floats from Lua and plays a white fade out then in on the game
// manager's second effect player.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2677.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

// The second effect player sits 0x38 bytes after the first one (field_0x1040).
static inline void* SecondEffects() {
    return g_unk_7101d47310->field_0x1040 + 0x38;
}

s32 fn_7101096960(lua_State* L) {
    f32 fadeOut = 0.0f;
    f32 hold = 0.0f;
    f32 fadeIn = 0.0f;
    if (fn_71010c0270(L, "fff", &fadeOut, &hold, &fadeIn)) {
        {
            base::math::CVector3D white;
            white.x = 1.0f;
            void* effects = SecondEffects();
            white.y = 1.0f;
            white.z = 1.0f;
            fn_7101053850(effects, (UnkVec_710048a194*)&white, 0, fadeOut, 1.0f);
        }
        {
            base::math::CVector3D white;
            void* effects = SecondEffects();
            white.x = 1.0f;
            white.y = 1.0f;
            white.z = 1.0f;
            fn_7101053c14(effects, fadeOut + hold, fadeIn, &white, 1.0f);
        }
    }
    return 0;
}

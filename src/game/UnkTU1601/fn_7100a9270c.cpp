// CThermalDeviceComponent's unit (tools/tu_map.py unit 1601): after the base update, moves the lit
// level of the two shared render parameters (eight floats in two vectors) from the previous index to
// the current one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/CComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1601.h"
#include "game/UnkTU315.h"
#include "types.h"

using base::math::CVector4D;

struct UnkThermalDevice_la9270c {
    u8 pad_0x0[0x53c];
    s32 level;     // 0x53c
    s32 previous;  // 0x540
};

// The value of each of the eight heat levels.
extern f32* const g_unk_7101a93290[8] __attribute__((visibility("hidden")));

// Sets the value of heat level `level` (its number plus one when it is the active one, 0 otherwise) and
// passes the two render parameters to the renderer (levels 0 to 7 only).
static inline void SetHeatLevel_la9270c(s32 level, bool active) {
    if ((u32)level < 8) {
        f32* value = g_unk_7101a93290[level];
        *value = active ? level + 1.0f : 0.0f;
        fn_710021a0b4(g_unk_7101d47300, &g_unk_710164b5f0, &g_unk_7172751c18);
        fn_710021a0b4(g_unk_7101d47300, &g_unk_710164b5f8, &g_unk_7101a92ec0);
    }
}

void fn_7100a9270c(UnkThermalDevice_la9270c* self) {
    fn_71010c4230(reinterpret_cast<UnkHandleOwner_71010c4230*>(self));
    s32 level = self->level;
    if (level == self->previous) {
        SetHeatLevel_la9270c(level, false);
    } else {
        SetHeatLevel_la9270c(self->previous, false);
        SetHeatLevel_la9270c(self->level, true);
    }
}

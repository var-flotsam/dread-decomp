// CMinimapManager unit (tools/tu_map.py): stores a flag at +0xd63d6b, passes it to the object at +0xd64548
// (fn_7100eb7358), then copies that object's float at +8 into a unit global and hands it to the render manager's
// pass parameter 0xe936254db735c615 (mode 2); the float is returned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/UnkTimedCurve.h"
#include "game/UnkRenderManager.h"
#include "types.h"

extern f32 g_unk_71729cdb4c __attribute__((visibility("hidden")));

struct UnkMinimapManager_le943a0 {
    u8 pad_0x0[0xd63d6b];
    bool field_0xd63d6b;
    u8 pad_0xd63d6c[0xd64548 - 0xd63d6c];
    UnkTimedCurve field_0xd64548;
};
static_assert(__builtin_offsetof(UnkMinimapManager_le943a0, field_0xd64548) == 0xd64548, "UnkMinimapManager_le943a0 layout");

f32 fn_7100e943a0(char* self, bool flag) {
    UnkMinimapManager_le943a0* manager = reinterpret_cast<UnkMinimapManager_le943a0*>(self);
    manager->field_0xd63d6b = flag;
    unk_gui::fn_7100eb7358(&manager->field_0xd64548, flag, 0);
    // the next field is addressed from self, not from the call's argument kept in a register
    asm("" : "+r"(self));
    f32 v = reinterpret_cast<UnkMinimapManager_le943a0*>(self)->field_0xd64548.duration;
    g_unk_71729cdb4c = v;
    fn_7100219294(g_unk_7101d47300, 0xe936254db735c615, &g_unk_71729cdb4c, 2);
    return v;
}

// CCharClassSetSlomoCustomEvent (unit 2290 of tools/tu_map.py): takes a reference on the shared slow-motion
// settings (+0x18, count at +0x44) and hands them (+0x10 of that object) with the event's two values (+0xc,
// +0x10) to the game manager's fn_7100df6d3c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkSlomoSettings.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkSetSlomoCustomEvent_cd8d78 {
    u8 pad_0x0[0xc];
    f32 a;
    f32 b;
    u8 pad_0x14[0x4];
    UnkSlomoSettings* settings;
};

void CCharClassSetSlomoCustomEvent_ForwardSlomoParams(UnkSetSlomoCustomEvent_cd8d78* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    f32 a = self->a, b = self->b;
    ++self->settings->ref_count;
    fn_7100df6d3c(manager, self->settings->body, a, b);
}

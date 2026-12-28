// CCharClassFadeOutEvent (unit 2241): starts the fade-out effect on the game manager's effect player in the
// event's colour, for the event's duration at full scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

struct UnkFadeOutEvent_cbaa98 {
    u8 pad_0x0[0xc];
    f32 duration;                // 0xc
    UnkVec_710048a194 color;     // 0x10
};

void fn_7100cbaa98(UnkFadeOutEvent_cbaa98* self) {
    void* effects = g_unk_7101d47310->field_0x1040;
    f32 duration = self->duration;
    u64 xy = self->color.xy;
    u32 z = self->color.z;
    UnkVec_710048a194 color;
    color.xy = xy;
    color.z = z;
    fn_7101053850(effects, &color, 1, duration, 1.0f);
}

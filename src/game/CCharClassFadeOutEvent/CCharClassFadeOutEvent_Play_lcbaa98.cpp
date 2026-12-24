// CCharClassFadeOutEvent (unit 2241): starts the fade-out effect on the game manager's effect player at the
// event's position, for the event's duration at full scale.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkGameManager.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

struct UnkFadeOutEvent_cbaa98 {
    u8 pad_0x0[0xc];
    f32 duration;                // 0xc
    UnkVec_710048a194 position;  // 0x10
};

void fn_7100cbaa98(UnkFadeOutEvent_cbaa98* self) {
    void* effects = g_unk_7101d47310->field_0x1040;
    f32 duration = self->duration;
    u64 xy = self->position.xy;
    u32 z = self->position.z;
    UnkVec_710048a194 position;
    position.xy = xy;
    position.z = z;
    fn_7101053850(effects, &position, 1, duration, 1.0f);
}

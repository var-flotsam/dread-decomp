// CPickable unit: stores a position and moves each attached sub-object to a spread-out offset of it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CPickable.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "types.h"

struct UnkStruct_71007455dc;

void fn_7100f06034(UnkPickable* self, const f32* pos) {
    self->pos.x = pos[0];
    self->pos.y = pos[1];
    self->pos.z = pos[2];
    if (self->partCount == 0) {
        return;
    }
    f32 zero = 0.0f;
    alignas(8) f32 out[3];
    for (u64 i = 0; i < self->partCount; i++) {
        f32 step = (f32)(u32)i * 0.1f;
        f32 spread = step * zero;
        f32 px = pos[0];
        f32 py = pos[1];
        f32 pz = pos[2];
        UnkStruct_71007455dc* part = self->parts[i];
        out[0] = spread + px;
        out[1] = spread + py;
        out[2] = step + pz;
        fn_710074566c(reinterpret_cast<UnkUnit2560Element*>(part), out);
    }
}

// Sets the interpolated integer of fn_7100105f94's block (at +0x64) from a value used as is,
// capped at 16000 (-1 also meaning 16000): with a zero time it jumps there and tells the
// listener the new value, otherwise it starts a transition from the current value. Called by
// fn_71000fc98c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkInterp_7100105f94.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkInterp_7100105f1c;

void fn_7100105f1c(UnkInterp_7100105f1c* self_, s32 value, f32 time) {
    auto* self = reinterpret_cast<UnkInterp_7100105f94*>(self_);
    if (self->current == value)
        return;
    s32 v = value == -1 ? 16000 : (value < 16000 ? value : 16000);
    if (time == 0.0f) {
        self->target = v;
        self->start = v;
        self->current = v;
        fn_71000ffd4c(self->field_0x78, self, v);
        self->field_0xe0 = self->current;
    } else {
        self->start = self->current;
        self->target = v;
        self->field_0x70 = time;
        self->field_0x74 = 0.0f;
    }
}

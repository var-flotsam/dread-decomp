// CBossRushSurvivalConfiguration's unit (tools/tu_map.py): the constructor and move constructor of a
// record of four arrays with allocator flags 0xe (step 10, the default allocator; the second built out
// of line, fn_7100dcf890, with 5) and a last word.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2544.h"
#include "game/UnkSurvivalArray_b42a3.h"
#include "types.h"

struct UnkSurvivalConfiguration_b42a3 {
    UnkSurvivalArray_b42a3 a;
    UnkSurvivalArray_b42a3 b;  // built out of line (fn_7100dcf890)
    UnkSurvivalArray_b42a3 c;
    UnkSurvivalArray_b42a3 d;
    u64 field_0xa0;
};

void fn_7100dcfce8(UnkSurvivalConfiguration_b42a3* self) {
    self->a.Init();
    fn_7100dcf890(&self->b, 5, 0xe);
    self->c.Init();
    self->d.Init();
    self->field_0xa0 = 0;
}

// The move constructor: each array takes the other's, then the last word is copied.
// CLEANUP(steering): fixed-store: each array's count and capacity are copied as one word
void fn_7100dcfd9c(UnkSurvivalConfiguration_b42a3* self, UnkSurvivalConfiguration_b42a3* other) {
    self->a.MoveFrom(other->a);
    self->b.MoveFrom(other->b);
    self->c.MoveFrom(other->c);
    self->d.MoveFrom(other->d);
    self->field_0xa0 = other->field_0xa0;
}

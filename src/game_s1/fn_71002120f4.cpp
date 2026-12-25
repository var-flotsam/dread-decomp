// Rebuilds the quantised bounds of an object: after the base update, reads its minimum and
// maximum corner through two virtual getters and stores each component times ten as an int.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBounded.h"
#include "game/UnkXformNode.h"
#include "types.h"

void fn_7100216090(UnkBounded* self, const void* arg);  // reads the source at `arg`

// `arg` (x1) reaches the base update untouched in the original (tools/forwarded_args.py).
void fn_71002120f4(UnkBounded* self, const void* arg) {
    fn_7100216090(self, arg);
    base::math::Vector3 mn = self->GetMin();
    base::math::Vector3 mx = self->GetMax();
    self->min_x10 = (s32)(mn.x * 10.0f);
    self->min_y10 = (s32)(mn.y * 10.0f);
    self->min_z10 = (s32)(mn.z * 10.0f);
    self->max_x10 = (s32)(mx.x * 10.0f);
    self->max_y10 = (s32)(mx.y * 10.0f);
    self->max_z10 = (s32)(mx.z * 10.0f);
}

// Unit 42 of tools/tu_map.py: a filtered walk over a sorted array of object pointers. The cursor
// (+0x18) steps through the slice, objects whose flags pass the iterator's mask/filter get their
// vf_0x18 called with a {token, context} pair, and the walk stops once the call bumped the token
// (+0x8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkWalkVisit.h"
#include "types.h"

bool fn_7100068950(UnkWalk_ovb0274* self, f32 key, bool fromStart, bool toEnd, bool skipFlagged) {
    if (!self->list || !self->list->keys.count)
        return false;
    if (!fromStart && !toEnd) {
        self->cursor = fn_710006993c(self->list, key);
        return false;
    }
    UnkWalkObject_ovb0274** lower = fromStart ? self->cursor : fn_710006993c(self->list, key);
    UnkWalkObject_ovb0274** upper = toEnd ? fn_71000699a0(self->list, key) : fn_710006993c(self->list, key);
    if (self->cursor > lower)
        self->cursor = lower;
    if (lower > upper)
        upper = &self->list->data[self->list->keys.count];
    return fn_71000687d8(self, lower, upper, skipFlagged);
}

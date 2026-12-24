// Unit 42: visits the walk's objects from the cursor up to the bound found for `key`, and stops, returning
// true, once a call changed the token. Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkWalkVisit.h"

bool fn_71000686e0(UnkWalk_ovb0274* self, f32 key) {
    if (!self->list || !self->list->keys.count)
        return false;
    UnkWalkObject_ovb0274** end = fn_71000699a0(self->list, key);
    return self->VisitRange(self->cursor, end, false);
}

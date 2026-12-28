// Unit 42: sends the walk's arguments to each object of a range that passes the walk's filter (with
// `skipFlagged`, never to one of kind 1). Stops behind the object whose call changed the token and returns
// true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkWalkVisit.h"

bool fn_71000687d8(UnkWalk_ovb0274* self, UnkWalkObject_ovb0274** begin, UnkWalkObject_ovb0274** end,
                   bool skipFlagged) {
    UnkWalkToken token = self->args.token;
    for (self->cursor = begin; self->cursor < end; ++self->cursor) {
        UnkWalkObject_ovb0274* object = *self->cursor;
        u32 kind = object->Kind();
        if (skipFlagged && kind != 0)
            continue;
        if (self->active && self->Accepts(object, kind))
            object->vf_0x18(self->args);
        if (token != self->args.token) {
            ++self->cursor;
            return true;
        }
    }
    return false;
}

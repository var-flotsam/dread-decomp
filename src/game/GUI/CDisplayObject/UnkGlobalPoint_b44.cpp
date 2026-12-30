// GUI::CDisplayObject: the inverse of fn_71011cf12c (UnkLocalPoint.cpp): a point taken out of the
// object's local space, after stale derived state is brought up to date (fn_71011cee40): moved by the
// object's position (+0x40), multiplied by its scale (+0x54, +0x58), then turned by its angle (+0x48),
// a result the original drops.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "reflected/GUI/CDisplayObject.h"
#include "types.h"

UnkVec2Result fn_71011cf0a8(UnkGuiDisplayObject* self, const UnkVec2Result& point) {
    UnkVec2Result r(point);
    if (self->field_0x183)
        fn_71011cee40(self);
    const GUI::DisplayState* p = &reinterpret_cast<const GUI::CDisplayObject*>(self)->derived_state;
    f32 x = p->position.x + r.x;
    f32 y = p->position.y + r.y;
    r.x = x * p->scale.x;
    r.y = y * p->scale.y;
    // The turned point is dropped: the result is the unturned one.
    RotateVec2ByAngle(r, p->angle);
    return r;
}

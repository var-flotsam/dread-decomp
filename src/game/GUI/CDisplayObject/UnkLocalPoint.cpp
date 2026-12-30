// GUI::CDisplayObject: a point taken into the object's local space, after stale derived state is
// brought up to date (fn_71011cee40): divided by the object's scale (+0x54, +0x58), and in
// fn_71011cf12c first moved by minus its position (+0x40) then turned by minus its
// angle (+0x48), a result the original drops.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "reflected/GUI/CDisplayObject.h"
#include "types.h"

static inline const GUI::DisplayState* Placement(UnkGuiDisplayObject* self) {
    return &reinterpret_cast<const GUI::CDisplayObject*>(self)->derived_state;
}

UnkVec2Result fn_71011cf1b4(UnkGuiDisplayObject* self, const UnkVec2Result& point) {
    UnkVec2Result r(point);
    if (self->field_0x183)
        fn_71011cee40(self);
    r.x = r.x / Placement(self)->scale.x;
    r.y = r.y / Placement(self)->scale.y;
    return r;
}

UnkVec2Result fn_71011cf12c(UnkGuiDisplayObject* self, const UnkVec2Result& point) {
    UnkVec2Result r(point);
    if (self->field_0x183)
        fn_71011cee40(self);
    const GUI::DisplayState* p = Placement(self);
    f32 x = r.x - p->position.x;
    f32 y = r.y - p->position.y;
    r.x = x / p->scale.x;
    r.y = y / p->scale.y;
    // The turned point is dropped: the result is the unturned one.
    RotateVec2ByAngle(r, -p->angle);
    return r;
}

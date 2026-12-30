// GUI::CDisplayObject (unit 2747): whether a point lies on the object, after stale derived state is
// brought up to date: tested against its shape (+0x148) when it has one, else against its scaled
// rectangle. As in the local-point helpers, the turned point is dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiPos.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2747.h"
#include "types.h"

UnkGuiPos fn_71011f6344(const UnkGuiAnchor* self);

// The fields read here.
struct UnkGuiHitFields {
    u8 pad_0x0[0x38];
    UnkGuiAnchor anchor;  // 0x38: the derived state's anchor
    f32 angle;            // 0x48
    u8 pad_0x4c[0x40];
    f32 width;    // 0x8c
    f32 height;   // 0x90
    f32 scale_x;  // 0x94
    f32 scale_y;  // 0x98
    u8 pad_0x9c[0xac];
    UnkEntry* shape;  // 0x148
};
static_assert(__builtin_offsetof(UnkGuiHitFields, angle) == 0x48, "UnkGuiHitFields layout");
static_assert(__builtin_offsetof(UnkGuiHitFields, width) == 0x8c, "UnkGuiHitFields layout");
static_assert(__builtin_offsetof(UnkGuiHitFields, shape) == 0x148, "UnkGuiHitFields layout");

inline UnkVec2Result operator-(const UnkVec2Result& a, const UnkGuiPos& b) {
    return UnkVec2Result(a.x - b.x, a.y - b.y);
}

static inline bool InRange(f32 value, f32 size) {
    return value >= 0.0f && value <= size;
}

bool fn_71011cfe4c(UnkGuiDisplayObject* self, const UnkVec2Result& point) {
    if (self->field_0x183)
        fn_71011cee40(self);
    UnkGuiHitFields* f = reinterpret_cast<UnkGuiHitFields*>(self);
    const UnkGuiAnchor* anchor = &f->anchor;
    if (f->shape) {
        UnkVec2Result local = point - fn_71011f6344(anchor);
        RotateVec2ByAngle(local, -f->angle);
        return fn_7100116de0(f->shape, &local, false, true, 1.0f);
    }
    UnkVec2Result local = point - fn_71011f6344(anchor);
    RotateVec2ByAngle(local, -f->angle);
    return InRange(local.x, f->width * f->scale_x) && local.y >= 0.0f && local.y <= f->height * f->scale_y;
}

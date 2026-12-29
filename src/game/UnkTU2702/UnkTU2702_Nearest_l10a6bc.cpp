// Unit 2702 (CAIComponent): which of three candidate points is nearest, in the plane, to the owner's
// position (or to a given one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/UnkYamplotXAIView_l6f2de0.h"
#include "game/UnkYamplotXCandidate_l6f2de0.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkYamplotXPosOverride_l6f2de0 {
    f32 x;
    f32 y;
    bool valid;  // 0x8
};

inline f32 DistanceSq(const UnkYamplotXCandidate_l6f2de0* c, const CVector2D& pos) {
    if (c->id == -1 || c->slot == 0xff)
        return 3.4028235e38f;
    f32 dx = pos.x - c->x;
    f32 dy = pos.y - c->y;
    return dx * dx + dy * dy;
}

static inline CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

int fn_710110a6bc(UnkYamplotXAIView_l6f2de0* self, const UnkYamplotXCandidate_l6f2de0* candidates,
                  const UnkYamplotXPosOverride_l6f2de0* over) {
    CVector2D pos;
    CVector3D position = Position(self->owner);
    fn_710007b430(&pos, &position);
    if (over && over->valid) {
        pos.x = over->x;
        pos.y = over->y;
    }

    f32 d0 = DistanceSq(&candidates[0], pos);
    f32 d1 = DistanceSq(&candidates[1], pos);
    f32 d2 = DistanceSq(&candidates[2], pos);
    if (d0 <= d1 && d0 <= d2)
        return 0;
    if (d1 <= d2 && d1 <= d0)
        return 1;
    return 2;
}

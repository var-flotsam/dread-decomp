// Unit 818: tests whether a target point lies inside a view cone of an owner and has a clear line to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkCone_l573918 {
    u8 pad_0x0[0x3c];
    f32 range;  // 0x3c
    u8 pad_0x40[0x8];
    base::math::CVector2D origin;  // 0x48
    base::math::CVector2D facing;  // 0x50
    u8 pad_0x58[0x20];
    u8 active;  // 0x78
};

struct UnkSegment_l573918 {
    base::math::CVector2D a;
    base::math::CVector2D b;
    base::math::CVector2D delta;

    UnkSegment_l573918(const base::math::CVector2D& start, const base::math::CVector2D& end) {
        a = start;
        b = end;
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
};

struct UnkEmmyNearPart_A3_b64;

bool fn_7100573918(UnkEmmyNearPart_A3_b64* part, const base::math::CVector2D* target, f32 dist, f32 angle) {
    UnkCone_l573918* self = reinterpret_cast<UnkCone_l573918*>(part);
    if (!self->active) {
        return false;
    }
    f32 dx = target->x - self->origin.x;
    f32 dy = target->y - self->origin.y;
    f32 lenSq = dx * dx + dy * dy;
    f32 reach = self->range * dist;
    if (!(lenSq > 1.1920929e-7f && lenSq < reach * reach)) {
        return false;
    }
    f32 inv = 1.0f / sqrtf(lenSq);
    dx *= inv;
    dy *= inv;
    f32 dot = self->facing.x * dx + dy * self->facing.y;
    if (!(dot >= cosf(angle * 0.5f))) {
        return false;
    }
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? (UnkTree*)sub->field_0x820 : nullptr;
    UnkSegment_l573918 seg(base::math::CVector2D{self->origin.x - dx * 20.0f, self->origin.y - dy * 20.0f},
                           base::math::CVector2D{target->x - dx, target->y - dy});
    return !fn_7100d5c518(tree, 3, (const UnkBox*)&seg, nullptr, 2);
}

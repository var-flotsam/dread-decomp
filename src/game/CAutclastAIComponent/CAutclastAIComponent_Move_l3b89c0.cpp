// CAutclastAIComponent: sets the mover's velocity along y from the distance to the target position,
// signed by the side of the owner's z axis it lies on, scaled by the tunable and dt.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU218.h"
#include "game/UnkTU2523.h"
#include "types.h"

struct UnkAutclastTuning {
    u8 pad_0x0[0x5c];
    f32 speed;  // 0x5c
};

struct UnkAutclastMover {
    u8 pad_0x0[0x14c];
    base::math::CVector4D velocity;  // 0x14c
    u8 pad_0x15c[0x94];
    struct {
        u8 pad_0x0[0x30];
        base::math::CVector4D* velocity;  // 0x30
    }* mirror;  // 0x1f0
};

struct UnkAutclastTable {
    u8 pad_0x0[0x48];
    UnkAutclastMover** movers;  // 0x48
};

struct UnkAutclastLink78 {
    u8 pad_0x0[0x78];
    UnkAutclastTable* field_0x78;
};

struct UnkAutclastLink138 {
    u8 pad_0x0[0x138];
    UnkAutclastLink78* field_0x138;
};

struct UnkAutclastTarget {
    u8 pad_0x0[0x50];
    UnkAutclastLink138* field_0x50;
};

struct UnkAutclastOwner {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1b0];
    UnkAutclastTarget* field_0x228;
};

struct UnkAutclastAI {
    u8 pad_0x0[0x30];
    UnkAutclastOwner* owner;  // 0x30
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71003b89c0(UnkAutclastAI* self, f32 dt) {
    UnkAutclastTarget* target = self->owner->field_0x228;
    if (!target)
        return;
    UnkAutclastLink138* link = target->field_0x50;
    if (!link)
        return;
    u32 index = 0;
    u64 key = 0xa065f06442a5f548;
    if (!fn_7100199d88(link->field_0x138->field_0x78, &key, &index))
        return;
    UnkAutclastMover* mover = link->field_0x138->field_0x78->movers[index];
    base::math::CVector4D velocity = {0.0f, 0.0f, 0.0f, 0.0f};
    UnkKraidCreatureVec v = fn_7100d7be08(self->owner);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    f32 d = m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z;
    f32 sign = (d > 0.0f) - (d < 0.0f);
    f32 dist = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    f32 step = dist * sign * dt;
    velocity.y = reinterpret_cast<const UnkAutclastTuning*>(&g_tunable_char_class_autclast_ai_component)->speed * step;
    fn_710007b518(&mover->velocity, &velocity);
    if (mover->mirror)
        *mover->mirror->velocity = velocity;
}

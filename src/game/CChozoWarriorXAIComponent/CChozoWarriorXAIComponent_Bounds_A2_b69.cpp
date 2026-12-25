// CChozoWarriorXAIComponent's unit: the two limits along the owner's facing (the sign of its transform's m[2])
// from fn_71010fc31c / fn_71010fc284 (the CChozoWarriorAIComponent offsets), widened by 190 each way; the
// argument order flips when the owner faces left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkChozoWarriorAI_b66a2;

struct UnkChozoWarriorXOwner_A2_b69 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // +0x38
};

struct UnkChozoWarriorXAI_A2_b69 {
    u8 pad_0x0[0x30];
    UnkChozoWarriorXOwner_A2_b69* owner;  // +0x30
};

bool fn_710048f5cc(UnkChozoWarriorXAI_A2_b69* self, f32* a, f32* b) {
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    bool left = m.m[2] < 0.0f;
    f32* hi = left ? a : b;
    f32* lo = left ? b : a;
    UnkChozoWarriorAI_b66a2* ai = reinterpret_cast<UnkChozoWarriorAI_b66a2*>(self);
    CAIComponent_GetPathFirstLegStartX(ai, lo);
    fn_71010fc284(ai, hi);
    *lo += 190.0f;
    *hi += -190.0f;
    return true;
}

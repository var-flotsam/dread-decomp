// Steps a hand-over: with a position object present, takes its position (or, when it has an
// object at +0x1f8, the position that object's fn_7100979a60 answers; zero without a position
// object on the second look), narrows it to two components, runs fn_71005528fc on it, then
// fn_7100552a34 with the result and the flag. Returns whether a pair of state bytes at +0x14c34
// allows the transition (running fn_7100544fb8 when the first byte is clear).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU811.h"
#include "game/UnkVec3Bits.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkStepper {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0x14bfc];
    u8 field_0x14c34;
    u8 field_0x14c35;
};

// Updates whether the owner can reach its target and returns it (src/game/UnkTU811/UnkTU811_UpdateReach_l544fb8.cpp).
struct UnkEmmyAI_l544fb8;

static inline CVector3D Position_l5416bc(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Where the owner's target stands: its place when it has one, else its transform; zero without a target.
static inline void GetTargetPosition_l5416bc(UnkActor* owner, CVector3D* out) {
    UnkActor* target = fn_7100d7c990(owner);
    if (!target) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    *out = Position_l5416bc(target);
    if (target->field_0x1f8) {
        UnkVec3Bits place = fn_7100979a60(static_cast<UnkPlace*>(target->field_0x1f8));
        out->x = place.x;
        out->y = place.y;
        out->z = place.z;
    }
}

bool fn_71005416bc(UnkStepper* self, bool flag) {
    bool found = false;
    if (fn_7100d7c990(self->field_0x30)) {
        CVector3D pos;
        GetTargetPosition_l5416bc(self->field_0x30, &pos);
        CVector2D point;
        fn_710007b430(&point, &pos);
        found = fn_71005528fc(self, &point);
    }
    // The same component, in the quiet flag's setter's layout.
    fn_7100552a34(reinterpret_cast<UnkEmmyAI_l552a34*>(self), found, flag);
    if (!self->field_0x14c35)
        return false;
    if (self->field_0x14c34)
        return true;
    fn_7100544fb8(reinterpret_cast<UnkEmmyAI_l544fb8*>(self), false);
    return self->field_0x14c35 != 0;
}

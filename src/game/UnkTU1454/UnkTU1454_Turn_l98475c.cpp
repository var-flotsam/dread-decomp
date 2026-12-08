// Unit 1454: applies a pending turn to a target's matrix (the rotation fn_7100983970 builds), then
// clears it. Names and layouts are placeholders.
#include "types.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/UnkTU1450.h"

struct UnkTurnSelf_l98475c {
    u8 pad_0x0[0x3e4];
    f32 pending_turn;  // 0x3e4
};

struct UnkTurnOwner_l98475c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    UnkStateSet_1441* animation;  // 0x220
};

struct UnkTurnTarget_l98475c {
    u8 pad_0x0[0x78];
    base::math::Matrix44 matrix;  // 0x78
};

base::math::Matrix44 fn_7100983970(UnkTurnTarget_l98475c* target, bool flag, f32 turn);
bool fn_7100076a5c(const base::math::Matrix44* m);

void fn_710098475c(UnkTurnSelf_l98475c* self, void*, void*, UnkTurnTarget_l98475c* target) {
    UnkTurnOwner_l98475c* owner = reinterpret_cast<UnkTurnOwner_l98475c*>(
        fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)));
    if (fn_7101179870(owner->animation)) {
        f32 turn = self->pending_turn;
        if (turn == 0.0f)
            return;
        base::math::Matrix44 result = fn_71000127c8(target->matrix, fn_7100983970(target, true, turn));
        base::math::CopyMatrix(&target->matrix, result);
    } else {
        f32 turn = self->pending_turn;
        if (turn == 0.0f)
            turn = fn_710002614c(&owner->transform).m[2] >= 0.0f ? 1.0f : -1.0f;
        base::math::Matrix44 rotation = fn_7100983970(target, true, turn);
        if (!fn_7100076a5c(&rotation)) {
            base::math::Matrix44 result = fn_71000127c8(target->matrix, rotation);
            base::math::CopyMatrix(&target->matrix, result);
            return;
        }
    }
    self->pending_turn = 0.0f;
}

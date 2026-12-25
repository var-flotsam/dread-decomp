// The CSamusFloorSlideMovementState::CParams unit: per-frame update of the floor slide while it slides
// (state 2): adds up the distance and time slid and, past the settings' limit, ends the slide.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CMovementComponent.h"
#include "game/CPlayerInfo.h"
#include "game/CSamusFloorSlideMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSamusSettings.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkSlidePos_l99295c {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkSlideOwner_l99295c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220

    UnkSlidePos_l99295c Pos() const {
        UnkSlidePos_l99295c pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        return pos;
    }
};

struct UnkSlideUpdate_l99295c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkSlideOwner_l99295c* owner;   // 0x30
    UnkGroundPlayer_b52* movement;  // 0x38
    u8 pad_0x40[0x158];
    s32 state;          // 0x198
    f32 distance;       // 0x19c
    f32 time;           // 0x1a0
    f32 max_time;       // 0x1a4
    UnkSlidePos_l99295c last_pos;  // 0x1a8
    f32 field_0x1b4;
    UnkSlidePos_l99295c start_pos;  // 0x1b8
    bool ended;         // 0x1c4
    u8 pad_0x1c5[0x3];
    f32 field_0x1c8;
    f32 field_0x1cc;
    f32 field_0x1d0;
    f32 field_0x1d4;

    bool vf_0x130(bool a, bool b, void* c) {
        return reinterpret_cast<bool (*)(UnkSlideUpdate_l99295c*, bool, bool, void*)>(vtable[0x130 / 8])(this, a, b,
                                                                                                         c);
    }
};
static_assert(__builtin_offsetof(UnkSlideUpdate_l99295c, field_0x1d4) == 0x1d4, "layout");

struct UnkFloorSlide_l9931f4;

void fn_710099295c(UnkFloorSlide_l9931f4* slide, f32 dt) {
    UnkSlideUpdate_l99295c* self = reinterpret_cast<UnkSlideUpdate_l99295c*>(slide);
    if (self->state != 2)
        return;

    self->distance += __builtin_fabsf(self->last_pos.x - self->owner->x);

    f32 limit;
    if (fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))
        limit = g_tunable_samus_movement.field_0x28 - self->field_0x1d0 - self->field_0x1d4;
    else
        limit = g_tunable_samus_movement.field_0x24 - self->field_0x1c8 - self->field_0x1cc;
    if (self->field_0x1b4 >= 0.0f)
        limit += -50.0f;

    // The callee's lifted signature returns a byte; only its low bit is the answer.
    if (fn_7100f0e228(reinterpret_cast<char*>(g_unk_7101d47310->field_0x38)))
        self->time += dt;

    if (self->distance >= limit || self->time >= self->max_time) {
        self->ended = true;
        if (self->vf_0x130(false, false, nullptr)) {
            self->field_0x1b4 = -1.0f;
        } else if (self->field_0x1b4 < 0.0f) {
            self->field_0x1b4 = 0.0f;
            self->start_pos = self->owner->Pos();
        }
        if (!fn_7100992c0c(reinterpret_cast<UnkFloorSlide_l992c0c*>(self)) && self->field_0x1b4 < 0.0f &&
            !fn_71010d1598(self->movement) && !fn_710117b348(self->owner->animation, fn_7100c1a968())) {
            UnkSpitSend(self->owner->animation, 0x426338fc090b4c5d, 0xf4061ff25a2163d6);
            self->state = 3;
            fn_7100992724(reinterpret_cast<UnkSlideState_ovb0004*>(self));
        }
    }

    self->last_pos = self->owner->Pos();
}

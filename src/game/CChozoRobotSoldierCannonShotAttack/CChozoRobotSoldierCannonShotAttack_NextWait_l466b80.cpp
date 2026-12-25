// CChozoRobotSoldierCannonShotAttack's unit: after a shot, sets the wait before the next one from the current
// pattern entry and the number of shots fired, or, when there is to be none, the time to finish the attack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CChozoRobotSoldierCannonShotPattern.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "types.h"

// The tunable of the attack, as far as this function reads it.
struct UnkCannonShotTunable_l466b80 {
    u8 pad_0x0[0x2c];
    f32 time_to_finish;  // 0x2c
};

// The waits of one entry of the pattern.
struct UnkCannonShotWaits_l466b80 {
    u8 pad_0x0[0x8];
    f32 field_0x8;   // after an even shot from the third on
    f32 field_0xc;   // after an odd shot
    f32 field_0x10;  // after the second shot
};

struct UnkCannonShotPattern_l466b80 {
    u8 pad_0x0[0xf0];
    UnkCannonShotWaits_l466b80** entries;  // 0xf0

    const UnkCannonShotWaits_l466b80& At(u32 index) const { return *entries[index]; }
};

struct UnkCannonShotTarget_l466b80 {
    u8 pad_0x0[0x200];
    f32 field_0x200;
};

struct UnkCannonShotAttack_l466b80 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkCannonShotPattern_l466b80* pattern;  // 0x28
    u8 pad_0x30[0x8];
    f32 wait;  // 0x38
    u8 pad_0x3c[0x4];
    s32 shots;  // 0x40
    u8 pad_0x44[0x4];
    f32 finish_timer;  // 0x48
    u8 pad_0x4c[0x10];
    bool field_0x5c;
    bool field_0x5d;
    u8 pad_0x5e[0xe];
    u32 entry;  // 0x6c

    const UnkCannonShotWaits_l466b80& Waits() const { return pattern->At(entry); }

    void Finish() {
        finish_timer = reinterpret_cast<const UnkCannonShotTunable_l466b80&>(
                           g_tunable_char_class_chozo_robot_soldier_cannon_shot_attack)
                           .time_to_finish;
    }
};
static_assert(__builtin_offsetof(UnkCannonShotAttack_l466b80, entry) == 0x6c, "layout");

// Whether the target can take more than the first shots.
static inline bool CanGoOn(UnkActor* target) {
    return target && target->field_0x208 && fn_71009e8524(target->field_0x208) &&
           static_cast<UnkCannonShotTarget_l466b80*>(target->field_0x208)->field_0x200 > 2.0f;
}

struct UnkCannonShotAttack_l465598;

void fn_7100466b80(UnkCannonShotAttack_l465598* attack) {
    UnkCannonShotAttack_l466b80* self = reinterpret_cast<UnkCannonShotAttack_l466b80*>(attack);
    if (self->field_0x5c) {
        self->Finish();
    } else if (self->shots >= 3) {
        if (CanGoOn(fn_7100d7c990(self->owner))) {
            switch (self->shots % 2) {
            case 1:
                self->wait = self->Waits().field_0xc;
                break;
            case 0:
                self->wait = self->Waits().field_0x8;
                break;
            }
        } else {
            self->Finish();
        }
    } else {
        switch (self->shots) {
        case 1:
            self->wait = self->Waits().field_0xc;
            break;
        case 2:
            self->wait = self->Waits().field_0x10;
            break;
        }
    }
    self->field_0x5d = false;
}

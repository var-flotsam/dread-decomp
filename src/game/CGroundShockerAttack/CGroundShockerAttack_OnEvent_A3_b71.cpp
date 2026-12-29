// CGroundShockerAttack's unit (tools/tu_map.py unit 856): its handling of an animation event (message type
// 3). In phase 2 the event with name hash 0x71b966d985d3d7c4 copies the tunable's value at +0x2c (when the
// attack has a target at +0x28) and moves the step to 3; in phase 4 the event with hash 0xf05d756d06130ba3
// copies the value at +0x30, tells the owner's CGroundShockerAIComponent (+0x240, fn_71005a50c8) and moves the
// step to 5. Always handled.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassGroundShockerAttack.h"
#include "reflected/CCharClassGroundShockerAttack/CTunableCharClassGroundShockerAttack.h"
#include "types.h"

using base::reflection::UnkTunable;


struct UnkGroundShockerAI_A3_b71;
void fn_71005a50c8(UnkGroundShockerAI_A3_b71* self);

struct UnkGroundShockerEvName_A3_b71 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkGroundShockerEv_A3_b71 {
    u8 pad_0x0[0x38];
    UnkGroundShockerEvName_A3_b71* name;
};

struct UnkGroundShockerEvHolder_A3_b71 {
    u8 pad_0x0[0x10];
    UnkGroundShockerEv_A3_b71* event;
};

struct UnkGroundShockerMsg_A3_b71 {
    u32 type;
    UnkGroundShockerEvHolder_A3_b71* holder;
};

struct UnkGroundShockerOwner_A3_b71 {
    u8 pad_0x0[0x240];
    base::reflection::ReflectedObject* ai;
};

struct UnkGroundShockerAttack_A3_b71 {
    u8 pad_0x0[0x8];
    UnkGroundShockerOwner_A3_b71* owner;
    u8 pad_0x10[0x18];
    void* target;
    u32 phase;
    u32 step;
    f32 field_0x38;
    f32 field_0x3c;
};

bool fn_71005a1010(UnkGroundShockerAttack_A3_b71* self, UnkGroundShockerMsg_A3_b71* msg) {
    if (msg->type == 3) {
        UnkGroundShockerEv_A3_b71* ev = msg->holder->event;
        auto& tunable = reinterpret_cast<CCharClassGroundShockerAttack::CTunableCharClassGroundShockerAttack&>(
            g_tunable_char_class_ground_shocker_attack);
        if (self->phase == 2) {
            if (ev->name->hash == 0x71b966d985d3d7c4) {
                if (self->target)
                    self->field_0x38 = tunable.fInitLoopDuration;
                self->step = 3;
            }
        } else if (self->phase == 4) {
            if (ev->name->hash == 0xf05d756d06130ba3) {
                if (self->target)
                    self->field_0x3c = tunable.fHitLoopDuration;
                if (base::reflection::ReflectedObject* ai = self->owner->ai) {
                    if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005a4004()))
                        fn_71005a50c8(reinterpret_cast<UnkGroundShockerAI_A3_b71*>(ai));
                }
                self->step = 5;
            }
        }
    }
    return true;
}

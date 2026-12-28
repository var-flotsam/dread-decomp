// CCooldownXBossLavaDropsAttack's unit (tools/tu_map.py unit 748): the attack's update. After the base step, once
// the AI component's (+0x240 of the owner) timer at +0x1581c has run out, updates the state machine at +0x68; then,
// with the animation (+0x220) and the target there, steps the AI and the attack and plays the pattern at +0x308:
// each due entry toggles one of four flags (+0x310), puts the entry's value into the tunable g_tunable_char_class_tweak_play_rate_track and
// sends the matching action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkUpdatedStateMachine.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkActor.h"
#include "reflected/CCharClassTweakPlayRateTrack/CTunableCharClassTweakPlayRateTrack.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 4, 5> UnkLavaDropsStates_l4c6b44;

struct UnkCooldownXBoss_l4d262c;
void fn_71004d262c(UnkCooldownXBoss_l4d262c* self, f32 dt, CVector3D* position);

struct UnkLavaDropsAttack_l4c7324;
void fn_71004c7324(UnkLavaDropsAttack_l4c7324* self);

struct UnkLavaDropsAI_l4c6b44 : ReflectedObject {
    u8 pad_0x8[0x1581c - 0x8];
    f32 field_0x1581c;
};

struct UnkLavaDropsEntry_l4c6b44 {
    u8 pad_0x0[0x8];
    u32 kind;
    f32 duration;
    f32 value;
    u8 pad_0x14[0x4];
};

struct UnkLavaDropsPattern_l4c6b44 {
    u8 pad_0x0[0x18];
    UnkLavaDropsEntry_l4c6b44* entries;
    u32 count;
};

struct UnkLavaDropsAttack_l4c6b44 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x68 - 0x10];
    UnkLavaDropsStates_l4c6b44 states;  // 0x68
    u8 pad_0x118[0x2f0 - 0x118];
    base::math::CVector3D position;  // 0x2f0
    u32 index;                       // 0x2fc
    f32 timer;                       // 0x300
    u8 pad_0x304[0x4];
    UnkLavaDropsPattern_l4c6b44* pattern;  // 0x308
    u32 flags[4];                          // 0x310
};
static_assert(__builtin_offsetof(UnkLavaDropsAttack_l4c6b44, states.pending) == 0x10c, "layout");
static_assert(__builtin_offsetof(UnkLavaDropsAttack_l4c6b44, flags) == 0x310, "layout");

// `dt` (s0) reaches the base update untouched in the original (tools/forwarded_args.py).
void fn_71004c6b44(UnkLavaDropsAttack_l4c6b44* self, f32 dt) {
    fn_71004c1968(reinterpret_cast<UnkWhipSend_b58*>(self), dt);
    auto* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
    UnkLavaDropsAI_l4c6b44* ai = fn_710009d50c(object->refl_GetDynamicClass(), fn_71004cf318())
                                     ? static_cast<UnkLavaDropsAI_l4c6b44*>(object)
                                     : nullptr;
    if (!(ai->field_0x1581c > 0.0f)) {
        UnkLavaDropsStates_l4c6b44* states = &self->states;
        states->busy = true;
        states->ApplyPending();
        u32 repeats = 0;
        while (states->current) {
            if (!states->UpdateCurrent(dt) || repeats++ > states->kLastRepeat)
                break;
        }
        states->busy = false;
    }

    UnkActor* owner = self->owner;
    void* animation = owner->field_0x220;
    UnkActor* target = fn_7100d7c990(owner);
    if (!ai || !animation || !target)
        return;
    fn_71004d262c(reinterpret_cast<UnkCooldownXBoss_l4d262c*>(ai), dt, &self->position);
    fn_71004c7324(reinterpret_cast<UnkLavaDropsAttack_l4c7324*>(self));
    self->timer -= dt;
    auto* tunable =
        reinterpret_cast<CCharClassTweakPlayRateTrack::CTunableCharClassTweakPlayRateTrack*>(&g_tunable_char_class_tweak_play_rate_track);
    while (self->timer <= 0.0f) {
        UnkLavaDropsPattern_l4c6b44* pattern = self->pattern;
        u32 index = self->index;
        u64 hash;
        u64 kind;
        switch (pattern->entries[index].kind) {
        case 0: {
            bool on = !self->flags[0];
            hash = on ? 0x320ca8d62d4bdc5f : 0x3b3f3ae583408f40;
            self->flags[0] = on;
            tunable->fCooldownXBossMoveArmSpeedLeftUp = pattern->entries[index].value;
            kind = 0x913c5999cc2002f8;
            break;
        }
        case 1: {
            bool on = !self->flags[1];
            hash = on ? 0xb88bb333589f1e7d : 0xea2ccffdda399b25;
            self->flags[1] = on;
            tunable->fCooldownXBossMoveArmSpeedLeftDown = pattern->entries[index].value;
            kind = 0xfc0afa18dd48957d;
            break;
        }
        case 3: {
            bool on = !self->flags[3];
            hash = on ? 0xd941e6771d0d47f4 : 0x379f4cf09661bcff;
            self->flags[3] = on;
            tunable->fCooldownXBossMoveArmSpeedRightDown = pattern->entries[index].value;
            kind = 0x8bb4f4733ec20d8c;
            break;
        }
        case 2: {
            bool on = !self->flags[2];
            hash = on ? 0xfd9567074c83fab6 : 0x4bdccbc985688acd;
            self->flags[2] = on;
            tunable->fCooldownXBossMoveArmSpeedRightUp = pattern->entries[index].value;
            kind = 0x8b59361142c681d2;
            break;
        }
        default:
            hash = ~0ull;
            kind = ~0ull;
            break;
        }
        UnkSpitSend(animation, hash, kind);
        self->index++;
        if (self->index >= self->pattern->count)
            self->index = 0;
        self->timer = self->pattern->entries[self->index].duration + self->timer;
    }
}

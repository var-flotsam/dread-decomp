// CKraidAIComponent unit: stops the sounds, ends a pending hold (vtable slot 0x210) and, while Kraid is alive,
// sends the target's movement state of kind 1 "magnetwallrelaxshot".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkAirState_B71a6;
void fn_710098b590(UnkAirState_B71a6* self, void*, const u64* value);

struct UnkKraidLife_l5fcea4 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70: 2 when dead
};

struct UnkKraidMoveState_l5fcea4 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;  // 0x10
};

struct UnkKraidTargetMove_l5fcea4 {
    u8 pad_0x0[0x280];
    u8 field_0x280[0x8];  // an object, passed by address
    u8 pad_0x288[0x2d18 - 0x288];
    base::UnkCountedArray<UnkKraidMoveState_l5fcea4*, 16> states;  // 0x2d18
};

struct UnkKraidAI_l5fcea4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x149d5 - 0x38];
    bool field_0x149d5;
    bool holding;  // 0x149d6
    u8 pad_0x149d7[0x1];
    void* held;  // 0x149d8

    // vtable slot 0x210
    void vf_0x210(void* object) {
        reinterpret_cast<void (*)(UnkKraidAI_l5fcea4*, void*)>(vtable[0x210 / 8])(this, object);
    }
};
static_assert(__builtin_offsetof(UnkKraidAI_l5fcea4, held) == 0x149d8, "layout");

void fn_71005fcea4(UnkKraidAI_l5fcea4* self) {
    fn_7100ed78c0(g_unk_71726af0b0);
    self->field_0x149d5 = false;
    if (self->holding && self->held) {
        self->holding = false;
        self->vf_0x210(self->held);
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    auto* life = static_cast<UnkKraidLife_l5fcea4*>(self->owner->field_0x1b8);
    if (life) {
        u64 id;  // declared here: its lifetime starts between the two tests
        if (target && life->state != 2) {
            auto* move = static_cast<UnkKraidTargetMove_l5fcea4*>(fn_7100d7c990(self->owner)->field_0x208);
            if (move) {
                if (UnkKraidMoveState_l5fcea4* state = base::FindState(move->states, 1)) {
                    id = StringCrc64("magnetwallrelaxshot", 19);
                    fn_710098b590(reinterpret_cast<UnkAirState_B71a6*>(state), move->field_0x280, &id);
                }
            }
        }
    }
}

// behaviortree::CParticleEnableEmission unit (tools/tu_map.py, the name from reflection): the status it
// reports: 6 before it is set up (+0x3b), 5 when it turns the emission on (+0x38) or does not wait for it to stop
// (+0x3a), else 2 while the effect at +0x28 of the object at +0x40 is still active (fn_71002084b4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU285.h"
#include "types.h"

// As src/game/UnkUnit285/UnkUnit285_UpdateActive_b46.cpp defines it.
struct UnkUnit285_b46a1;

struct UnkParticleEmissionTarget_b66a2 {
    u8 pad_0x0[0x28];
    u8 effect[1];
};

struct UnkParticleEnableEmission_b66a2 {
    u8 pad_0x0[0x38];
    bool bEnable;
    u8 pad_0x39;
    bool wait;
    bool started;
    u8 pad_0x3c[4];
    UnkParticleEmissionTarget_b66a2* target;
};

s32 CParticleEnableEmission_GetStatusAwaitingEmissionStop(UnkParticleEnableEmission_b66a2* self) {
    if (!self->started) {
        return 6;
    }
    if (!self->bEnable && self->wait &&
        fn_71002084b4(reinterpret_cast<UnkUnit285_b46a1*>(self->target->effect))) {
        return 2;
    }
    return 5;
}

// CNailongAIComponent's unit (tools/tu_map.py unit 937): after the base step (fn_7101106490) the timer at
// +0x14840 restarts and a new delay (+0x148c0) is drawn from the range of the owner's Nailong AI component's
// tunables: those at +0x146e8 for the attack at +0x146c8, those at +0x14780 for any other.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;

struct UnkShakernautAI_b64a4;
void fn_7101106490(UnkShakernautAI_b64a4* self, void* which);

// CNailongAIComponent's class (what fn_710061f464 returns).
extern __attribute__((visibility("hidden"))) CType g_unk_71726f7e68;

struct UnkNailongAttackDef_l6218f4 {
    u8 pad_0x0[0xf0];
    f32 min_delay;  // 0xf0
    f32 max_delay;  // 0xf4
};

struct UnkNailongOtherDef_l6218f4 {
    u8 pad_0x0[0xec];
    f32 min_delay;  // 0xec
    f32 max_delay;  // 0xf0
};

struct UnkNailongAI_l6218f4 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x146e0];
    UnkNailongAttackDef_l6218f4* attack_def;  // 0x146e8
    u8 pad_0x146f0[0x90];
    UnkNailongOtherDef_l6218f4* other_def;  // 0x14780
};
static_assert(__builtin_offsetof(UnkNailongAI_l6218f4, other_def) == 0x14780, "layout");

struct UnkNailongOwner_l6218f4 {
    u8 pad_0x0[0x240];
    UnkNailongAI_l6218f4* ai;  // 0x240
};

struct UnkNailongTimer_l6218f4 {
    f32 elapsed;  // 0x0
    u8 pad_0x4[0x7c];
    f32 delay;  // 0x80

    // Starts over, with a new delay drawn from the range.
    void Restart(f32 max, f32 min) {
        const f64 r = (rand() & 0x7fff) * (1.0 / 32767.0);
        elapsed = 0.0f;
        delay = min + (max - min) * static_cast<f32>(r);
    }
};

struct UnkNailongAIComponent_l6218f4 {
    u8 pad_0x0[0x30];
    UnkNailongOwner_l6218f4* owner;  // 0x30
    u8 pad_0x38[0x14690];
    u8 attack[0x178];  // 0x146c8
    UnkNailongTimer_l6218f4 timer;  // 0x14840
};
static_assert(__builtin_offsetof(UnkNailongAIComponent_l6218f4, timer) == 0x14840, "layout");

// The object as a CNailongAIComponent, or null when it is not one.
static inline UnkNailongAI_l6218f4* AsNailong(UnkNailongAI_l6218f4* ai) {
    if (!ai)
        return nullptr;
    const CClass* cls = ai->vf_0x0();
    fn_710061f464();
    return fn_710009d50c(cls, &g_unk_71726f7e68) ? ai : nullptr;
}

void fn_71006218f4(UnkNailongAIComponent_l6218f4* self, void* which) {
    fn_7101106490(reinterpret_cast<UnkShakernautAI_b64a4*>(self), which);
    UnkNailongAI_l6218f4* ai = AsNailong(self->owner->ai);
    if (which != self->attack)
        self->timer.Restart(ai->other_def->max_delay, ai->other_def->min_delay);
    else
        self->timer.Restart(ai->attack_def->max_delay, ai->attack_def->min_delay);
}

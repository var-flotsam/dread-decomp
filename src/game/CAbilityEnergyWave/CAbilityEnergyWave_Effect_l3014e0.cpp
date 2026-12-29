// CAbilityEnergyWave unit: tints `target` (slot 0xc8) with a colour, then claims the effect with hash
// 0x6923d83cbb01adc0 in the owner's world and plays it on all its parts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CFXComponent.h"
#include "game/CAbilityLayout.h"
#include "game/UnkFXObject_7101152b90.h"
#include "types.h"

struct UnkVec4_l3014e0 {
    f32 r, g, b, a;
};

struct UnkTarget_l3014e0 {
    void** vtable;
    void vf_0xc8(UnkVec4_l3014e0* tint) { reinterpret_cast<void (*)(UnkTarget_l3014e0*, UnkVec4_l3014e0*)>(vtable[25])(this, tint); }
};

struct UnkWorld;

struct UnkOwner_l3014e0 {
    u8 pad_0x0[0x280];
    UnkWorld* field_0x280;
};

struct UnkObject;
struct UnkEffect_l3014e0;

UnkEffect_l3014e0* fn_71003014e0(CAbilityComponent* self, UnkTarget_l3014e0* target) {
    UnkVec4_l3014e0 tint;
    tint.r = tint.g = tint.b = tint.a = 1.0f;
    if (target)
        target->vf_0xc8(&tint);
    UnkWorld* world = self->Owner<UnkOwner_l3014e0>()->field_0x280;
    UnkFXObject_7101152b90* part =
        reinterpret_cast<UnkFXObject_7101152b90*>(fn_7101152b90(world, 0x6923d83cbb01adc0ull));
    if (part) {
        if (fn_710114e668(reinterpret_cast<UnkObject*>(world), part->field_0xb)) {
            fn_710114fe8c(world, 0x6923d83cbb01adc0ull, 1, 1);
            part->vf_0x90(0);
            s32 count = part->vf_0xf0();
            for (s32 i = 0; i < count; ++i)
                part->vf_0xd0(i, 0, &tint, 1);
        } else {
            part = nullptr;
        }
    }
    return reinterpret_cast<UnkEffect_l3014e0*>(part);
}

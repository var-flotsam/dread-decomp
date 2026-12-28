// CShootActivatorComponent (unit of CCharClassShootActivatorComponent, tools/tu_map.py): fn_71008923cc sets
// the activator's sound (+0x468) from a charge amount: while it plays, the flag at +0x570 is cleared and its
// pitch and volume go from the tunables' minimums (CTunableShootActivatorComponent's fPitchMin and fVolumeMin,
// g_tunable_shoot_activator_component) up by the amount times the maximums at +0x4c8 and +0x4cc, clamped to the maximums, over
// 0.2 (fn_7100105da8, fn_7100105d34); otherwise a positive amount has the owner (+0x30) play the sound named at
// +0x450 (fn_7100d7c45c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/UnkShootActivator_ovb0126.h"
#include "game/UnkShootTunable_ovb0126.h"
#include "game/UnkSoundHandle_ovb0126.h"
#include "game/UnkSoundRef_ovb0126.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "types.h"

struct UnkInterp_7100105d34;

struct UnkActor;

namespace base::snd { struct SoundHandle; }
struct UnkEntityWithSound;

struct UnkShootActivator_ovb0126;

// v clamped to [min, max] (max first).
static inline f32 Clamp(f32 v, f32 min, f32 max) {
    f32 r = v >= max ? max : v;
    if (v <= min)
        return min;
    return r;
}

static inline UnkShootTunable_ovb0126& Tunable() {
    return *reinterpret_cast<UnkShootTunable_ovb0126*>(&g_tunable_shoot_activator_component);
}

static inline f32 Ramp(f32 min, f32 max, f32 amount) {
    return Clamp(min + max * amount, min, max);
}

void fn_71008923cc(UnkShootActivator_ovb0126* self, f32 amount) {
    if (self->sound.Playing()) {
        self->field_0x570 = false;
        auto* tunable = reinterpret_cast<UnkShootTunable_ovb0126*>(&g_tunable_shoot_activator_component);
        f32 pitch = Ramp(tunable->pitch_min, self->pitch_max, amount);
        f32 volume = Ramp(tunable->volume_min, self->volume_max, amount);
        fn_7100105da8(self->sound.Get(), pitch, 0.2f);
        fn_7100105d34(self->sound.Get(), volume, false, 0.2f);
    } else if (amount > 0.0f) {
        using Play = UnkSoundHandle_ovb0126 (*)(UnkEntityWithSound*, void*, void*, bool);
        self->sound = reinterpret_cast<Play>(&fn_7100d7c45c)(self->owner, self->sound_name, nullptr, false);
    }
}

// CShootActivatorComponent (unit of CCharClassShootActivatorComponent, tools/tu_map.py): the update. After the
// base update, runs the activation timer (+0x4bc) down to zero within the duration (+0x4b0), calling slot 0x1f0
// while it runs and 0x218 once it reaches the duration; while the sound fades (+0x570) lowers its volume with the
// remaining share, and stops it on the owner when the fade is over.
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

void fn_7100891690(UnkShootActivator_ovb0126* self, f32 dt) {
    fn_71008e1174(reinterpret_cast<UnkItemLifeUpdate_ovb0114*>(self), dt);
    f32 timer = self->timer;
    f32 duration = self->duration;
    if (timer > 0.0f && timer < duration) {
        self->timer = Clamp(timer - dt, 0.0f, duration);
        self->vtable->vf_0x1f0(self);
    } else if (timer >= duration) {
        self->vtable->vf_0x218(self);
    }
    if (!self->field_0x570)
        return;
    f32 fade = self->fade - dt;
    self->fade = fade;
    f32 share = fade / self->duration;
    f32 level = !(share <= 0.0f) ? (!(share >= 1.0f) ? share : 1.0f) : 0.0f;
    f32 scaled = self->volume_max * level;
    auto* tunable = reinterpret_cast<UnkShootTunable_ovb0126*>(&g_tunable_shoot_activator_component);
    f32 volume = Clamp(tunable->decrease_volume_factor * scaled, 0.0f, self->volume_max);
    if (self->sound.Playing())
        fn_7100105d34(self->sound.Get(), volume, false, 0.2f);
    if (level <= 0.0f) {
        fn_7100d7c548(reinterpret_cast<UnkActor*>(self->owner),
                      reinterpret_cast<const UnkStrIdPathPair*>(self->sound_name), 0.0f, 0.0f);
        self->field_0x570 = false;
    }
}

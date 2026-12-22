// CHeatRoomComponent's unit (tools/tu_map.py unit 1538): while the player is inside, keeps the
// "ThermalRoomEnter" sound playing and notes whether the environment knows the room's preset, then runs
// the damage trigger's update. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkEntityWithSound;
base::snd::SoundHandle fn_7100d7c3b0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);

struct UnkDamageTrigger_b0119;
void fn_7100a45cf0(UnkDamageTrigger_b0119* self, void* arg);

void* fn_7100d8efc0(void* manager, const CStrId* id);

inline UnkSound* base::snd::SoundHandle::Get() const { if (ref && ref->serial == serial && serial != -1) return ref->object; return nullptr; }

// Statics of this unit that are not written yet: the 16 bytes between the sound description's guard and
// the description.
namespace {
alignas(8) char unk_statics_0[0x10];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100a27414(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// The environment manager, built on first use.
static inline void* EnvironmentManager() {
    if (!g_unk_7101d47368) {
        void* manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return g_unk_7101d47368;
}

struct UnkHeatRoom_la27414 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* entity;  // 0x30
    u8 pad_0x38[0x9b8 - 0x38];
    u32 state;  // 0x9b8
    u8 pad_0x9bc[0xc50 - 0x9bc];
    CFilePathStrId enter_sound;    // 0xc50
    CStrId preset;                 // 0xc58
    u8 pad_0xc60[0x8];
    bool has_preset;               // 0xc68
    base::snd::SoundHandle sound;  // 0xc70
};
static_assert(__builtin_offsetof(UnkHeatRoom_la27414, sound) == 0xc70, "layout");

// CLEANUP(steering): padding: the unit's unwritten 16 bytes of statics between the sound guard and the sound
void fn_7100a27414(UnkHeatRoom_la27414* self, void* actor, void* arg) {
    if (fn_7100df5c38(g_unk_7101d47310, actor) && self->state == 0) {
        if (!self->sound.Get()) {
            static UnkSoundDesc s_sound;
            s_sound.field_0x8.field_0x0 = 0;
            s_sound.name.ReleaseAndTake(CStrId("ThermalRoomEnter", true));
            s_sound.path = self->enter_sound;
            s_sound.field_0x38 = 0.4f;
            self->sound =
                fn_7100d7c3b0(self->entity, reinterpret_cast<const u32*>(&s_sound), false, true, true);
        }
        self->has_preset = self->preset.data != &g_string_pool->empty &&
                           fn_7100d8efc0(EnvironmentManager(), &self->preset) != nullptr;
    }
    // The trigger's update is passed the third argument too, which its definition does not read.
    using Update = void (*)(UnkDamageTrigger_b0119*, void*, void*);
    reinterpret_cast<Update>(&fn_7100a45cf0)(reinterpret_cast<UnkDamageTrigger_b0119*>(self), actor, arg);
}

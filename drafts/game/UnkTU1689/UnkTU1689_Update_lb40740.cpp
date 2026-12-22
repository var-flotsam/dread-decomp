// Unit 1689 (GUI::CMapMenuController area): the map menu's per-frame update: steps its state machine, updates its
// parts and keeps two looping sounds playing, following the map's zoom and the scroll speed. Names and layouts
// are placeholders.
#include "../../../src/game/UnkSmRequest_A5_b73.h"
#include "base/snd/SoundSlot.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2566.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

extern unk_static_init::UnkEnumType g_unk_71729f0200;
extern unk_static_init::UnkEnumType g_unk_71729f0208;
extern f32 g_unk_7172763d10 __attribute__((visibility("hidden")));  // the scroll sound's base volume

struct UnkMapMenuPanel;
void fn_7100b40434(UnkMapMenuPanel* self, bool instant, f32 dt);
struct UnkMapMenu_lb3d2c8;
void fn_7100b40f2c(UnkMapMenu_lb3d2c8* self, u32 mode, f32 delay);

static const u32 kNoState_lb40740 = 0x7fffffff;

// Applies the state the machine was asked for, if it is one of the menu's five.
static inline void ApplyPending_lb40740(UnkSmMachine_A5_b73* machine) {
    if (machine->pending <= 4)
        SwitchState_A5_b73<kNoState_lb40740>(machine, machine->pending, machine->current);
}

struct UnkMapMenuPart_lb40740 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void Update(f32 dt);
};

struct UnkMapSoundVoice_lb40740 {
    u8 pad_0x0[0xec];
    f32 volume;  // 0xec
};

struct UnkMapData_lb40740 {
    u8 pad_0x0[0xbc];
    f32 zoom;  // 0xbc
};

struct UnkMapMenu_lb40740 {
    u8 pad_0x0[0xb4];
    bool active;  // 0xb4
    u8 pad_0xb5[0x17c];
    bool fast;  // 0x231
    u8 pad_0x232[0x296];
    f32 scroll_speed;  // 0x4c8
    u8 pad_0x4cc[0x44c];
    UnkSmMachine_A5_b73 machine;         // 0x918
    u8 pad_0x9c8[0x7e0];
    UnkMapMenuPart_lb40740* part;       // 0x11a8
    base::snd::SoundHandle zoom_sound;  // 0x11b0
    base::snd::SoundHandle scroll_sound;  // 0x11c0
    f32 last_zoom;                      // 0x11d0
};
static_assert(__builtin_offsetof(UnkMapMenu_lb40740, machine) == 0x918, "UnkMapMenu_lb40740 layout");
static_assert(__builtin_offsetof(UnkMapMenu_lb40740, part) == 0x11a8, "UnkMapMenu_lb40740 layout");
static_assert(__builtin_offsetof(UnkMapMenu_lb40740, last_zoom) == 0x11d0, "UnkMapMenu_lb40740 layout");

static inline UnkPlayingSound_ovb0074* Playing_lb40740(UnkSound* sound) {
    return reinterpret_cast<UnkPlayingSound_ovb0074*>(sound);
}

static inline UnkInterp_7100105d34* Interp_lb40740(UnkSound* sound) {
    return reinterpret_cast<UnkInterp_7100105d34*>(sound);
}

// CLEANUP(steering): barrier: in SwitchState_A5_b73, keeps the entering flag apart from the state pointer
void fn_7100b40740(UnkMapMenu_lb40740* self, f32 dt) {
    fn_71011d8fe4(reinterpret_cast<UnkNewGameScreen*>(self), dt);
    if (!self->active)
        return;
    // Steps the state machine: at most ten state changes a frame.
    UnkSmMachine_A5_b73& machine = self->machine;
    machine.busy = true;
    ApplyPending_lb40740(&machine);
    for (s32 i = 0; i < 10 && machine.current; ++i) {
        machine.current->vf_0x20(dt);
        if (machine.pending == kNoState_lb40740)
            break;
        ApplyPending_lb40740(&machine);
    }
    machine.busy = false;
    if (self->part)
        self->part->Update(dt);
    fn_7100b40434(reinterpret_cast<UnkMapMenuPanel*>(self), false, dt);
    fn_7100b40f2c(reinterpret_cast<UnkMapMenu_lb3d2c8*>(self), 0, dt);

    if (!self->zoom_sound.Get())
        self->zoom_sound = fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0200), self);
    if (self->zoom_sound.Get()) {
        f32 zoom = reinterpret_cast<UnkMapData_lb40740*>(fn_7100e8d8b0())->zoom;
        if (zoom != self->last_zoom) {
            fn_7100105c00(Playing_lb40740(self->zoom_sound.Get()), 0.2f);
            auto last_zoom = self->last_zoom;
            fn_7100105da8(Interp_lb40740(self->zoom_sound.Get()), zoom > last_zoom ? 0.9f : 1.0f, 0.2f);
            self->last_zoom = zoom;
        } else {
            fn_7100105bac(Playing_lb40740(self->zoom_sound.Get()), 0.03f);
        }
    }

    if (!self->scroll_sound.Get()) {
        self->scroll_sound = fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0208), self);
        UnkSound* started = self->scroll_sound.Get();
        g_unk_7172763d10 = started ? reinterpret_cast<UnkMapSoundVoice_lb40740*>(started)->volume : 0.0f;
    }
    if (UnkSound* sound = self->scroll_sound.Get()) {
        if (self->scroll_speed > 0.16f) {
            fn_7100105c00(Playing_lb40740(sound), 0.0f);
            fn_7100105d34(Interp_lb40740(self->scroll_sound.Get()),
                          self->fast ? g_unk_7172763d10 : g_unk_7172763d10 * 0.8f, false, 0.2f);
            fn_7100105da8(Interp_lb40740(self->scroll_sound.Get()),
                          self->fast ? 1.0f : self->scroll_speed * 0.1f + 0.8f, 0.0f);
        } else {
            fn_7100105bac(Playing_lb40740(sound), 0.1f);
        }
    }
}

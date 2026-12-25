// GUI::CHUD (unit 2751): one frame of the energy counter animation: advances its clock, counts the shown
// energy from its start to its end value (the label shows what is left of the current tank), sends the label,
// its companion and the current tank "OnEnergyRecover" or "OnDamageReceived" and, at the end, "OnEnergyFill"
// with its sound.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include "base/global/CRntString.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;

// The frame timer: the frame's length at +0x30.
struct UnkFrameTimer_5268 {
    u8 pad_0x0[0x30];
    f32 delta;  // 0x30
};

// A child of a composition.
struct UnkHudChild_5268 {
    UnkGuiDisplayObject* object;
    UnkHudChild_5268* next;
};

// The composition of the energy tanks.
struct UnkHudTanks_5268 {
    u8 pad_0x0[0x1d0];
    UnkHudChild_5268* children;  // 0x1d0

    UnkGuiDisplayObject* Child(s32 index) const {
        UnkHudChild_5268* child = children;
        for (s32 i = 0; i < index; ++i)
            child = child->next;
        return child->object;
    }
};

// A reference to an object of the HUD's layout.
template <class T>
struct UnkHudRef_5268 {
    u8 pad_0x0[0x10];
    T* target;  // 0x10
};

struct UnkHud_5268 {
    u8 pad_0x0[0x260];
    UnkHudRef_5268<UnkGuiDisplayObject>* life_label;  // 0x260
    u8 pad_0x268[0x48];
    UnkHudRef_5268<UnkGuiDisplayObject>* life_back;  // 0x2b0
    u8 pad_0x2b8[0x18];
    UnkHudRef_5268<UnkHudTanks_5268>* tanks;  // 0x2d0
    u8 pad_0x2d8[0x64];
    s32 tank_count;  // 0x33c
};
static_assert(__builtin_offsetof(UnkHud_5268, tank_count) == 0x33c, "UnkHud_5268 layout");

// The player's life component: the energy one tank holds.
struct UnkPlayerLife_5268 {
    u8 pad_0x0[0x30c];
    f32 tank_energy;  // 0x30c
};
struct UnkPlayer_5268 {
    u8 pad_0x0[0x1c0];
    UnkPlayerLife_5268* life;  // 0x1c0
};

void fn_71011e3464(UnkHud_5268* hud, UnkPlayerLife_5268* life);

// The energy animation.
struct UnkEnergyAnim_5268 {
    void* vtable;
    UnkHud_5268* hud;  // 0x8
    f32 duration;      // 0x10
    f32 elapsed;       // 0x14
    f32 speed;         // 0x18
    bool done;         // 0x1c
    s32 from;          // 0x20
    s32 to;            // 0x24
    f32 shown;         // 0x28
};

template <class T>
static inline T* Target(UnkHudRef_5268<T>* ref) {
    return ref ? ref->target : nullptr;
}

// Plays the named animation event (vtable slot 0x1e8).
static inline void SendEvent(UnkGuiDisplayObject* item, const char* event) {
    using Fn = void (*)(UnkGuiDisplayObject*, const char*, bool);
    (*reinterpret_cast<Fn**>(item))[0x1e8 / 8](item, event, false);
}

void fn_71011e5268(UnkEnergyAnim_5268* self) {
    UnkPlayerLife_5268* life = reinterpret_cast<UnkPlayer_5268*>(fn_7100dec788(g_unk_7101d47310))->life;
    s32 tank_energy = life ? (s32)life->tank_energy : 99;
    s32 count = self->to;
    s32 energy;
    f32 delta = reinterpret_cast<UnkFrameTimer_5268*>(g_unk_7101d47328)->delta;
    self->elapsed += delta * self->speed;
    if (self->elapsed <= self->duration) {
        f32 start = self->from;
        f32 progress = self->elapsed / self->duration;
        f32 range = count - self->from;
        self->shown = progress * range + start;
        count = (s32)__builtin_roundf(self->shown);
        energy = count % tank_energy;
    } else {
        energy = tank_energy - 1;
        self->done = true;
    }

    if (Target(self->hud->life_label)) {
        if (tank_energy > 0) {
            char text[16];
            sprintf(text, "%i", energy);
            fn_71011ec424(Target(self->hud->life_label), CRntString(text));
            self->hud->life_label->target->vf_0x88();
            fn_71011cd5a0(Target(self->hud->life_label));
        }
        UnkGuiDisplayObject* back = Target(self->hud->life_back);
        if (self->to > self->from) {
            SendEvent(self->hud->life_label->target, "OnEnergyRecover");
            SendEvent(back, "OnEnergyRecover");
            if (UnkHudTanks_5268* tanks = Target(self->hud->tanks)) {
                s32 index = count / tank_energy - 1;
                if (index >= 0)
                    SendEvent(tanks->Child(index), "OnEnergyRecover");
            }
        } else if (self->to < self->from) {
            SendEvent(self->hud->life_label->target, "OnDamageReceived");
            SendEvent(back, "OnDamageReceived");
        }
        if (self->done) {
            self->hud->tank_count = count / tank_energy;
            SendEvent(self->hud->life_label->target, "OnEnergyFill");
            SendEvent(back, "OnEnergyFill");
            fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f02b0), self->hud);
        }
    }
    fn_71011e3464(self->hud, life);
}

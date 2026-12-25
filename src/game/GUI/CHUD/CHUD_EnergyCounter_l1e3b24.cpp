// GUI::CHUD (unit 2751): the energy counter. On a change of the player's life, unless the HUD is hidden or the
// energy animation is playing, the label shows what is left of the current tank and each tank shows as full, empty
// or not there, with the events that go with a fill or with damage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CHUD.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "types.h"
#include "UnkHudStatics.h"

using base::global::CRntString;
using base::reflection::ReflectedObject;

struct UnkHud_5268;
struct UnkPlayerLife_5268;
void fn_71011e3464(UnkHud_5268* hud, UnkPlayerLife_5268* life);  // Shows the band the life is in.

// A child of a composition.
struct UnkHudChild_l1e3b24 {
    UnkGuiDisplayObject* object;
    UnkHudChild_l1e3b24* next;
};

// The composition of the energy tanks.
struct UnkHudTanks_l1e3b24 {
    u8 pad_0x0[0x1c8];
    s32 count;                      // 0x1c8
    UnkHudChild_l1e3b24* children;  // 0x1d0

    UnkGuiDisplayObject* Child(s32 index) const {
        UnkHudChild_l1e3b24* child = children;
        for (s32 i = 0; i < index; ++i)
            child = child->next;
        return child->object;
    }
};
static_assert(__builtin_offsetof(UnkHudTanks_l1e3b24, children) == 0x1d0, "UnkHudTanks_l1e3b24 layout");

// A reference to an object of the HUD's layout.
template <class T>
struct UnkHudRef_l1e3b24 {
    u8 pad_0x0[0x10];
    T* target;  // 0x10
};

struct UnkHud_l1e3b24 {
    void** vtable;
    u8 pad_0x8[0x22b];
    bool field_0x233;
    u8 pad_0x234[2];
    bool hidden;  // 0x236
    u8 pad_0x237[0x29];
    UnkHudRef_l1e3b24<UnkGuiDisplayObject>* life_label;  // 0x260
    u8 pad_0x268[0x68];
    UnkHudRef_l1e3b24<UnkHudTanks_l1e3b24>* tanks;  // 0x2d0
    u8 pad_0x2d8[0x64];
    s32 last_tanks;                // 0x33c: how many full tanks were last shown
    ReflectedObject** animations;  // 0x340
    u32 animation_count;           // 0x348
};
static_assert(__builtin_offsetof(UnkHud_l1e3b24, life_label) == 0x260, "UnkHud_l1e3b24 layout");
static_assert(__builtin_offsetof(UnkHud_l1e3b24, tanks) == 0x2d0, "UnkHud_l1e3b24 layout");
static_assert(__builtin_offsetof(UnkHud_l1e3b24, animation_count) == 0x348, "UnkHud_l1e3b24 layout");

// The player's life component.
struct UnkPlayerLife_l1e3b24 {
    u8 pad_0x0[0x54];
    f32 current;  // 0x54
    u8 pad_0x58[0x30c - 0x58];
    f32 tank_size;   // 0x30c: the energy one tank holds
    s32 max_tanks;   // 0x310
    s32 full_tanks;  // 0x314
};
static_assert(__builtin_offsetof(UnkPlayerLife_l1e3b24, tank_size) == 0x30c, "UnkPlayerLife_l1e3b24 layout");

struct UnkPlayer_l1e3b24 {
    u8 pad_0x0[0x1c0];
    UnkPlayerLife_l1e3b24* life;  // 0x1c0
};

template <class T>
static inline T* Target(UnkHudRef_l1e3b24<T>* ref) {
    return ref ? ref->target : nullptr;
}

// Plays the named animation event (vtable slot 0x1e8).
template <class T>
static inline void SendEvent(T* item, const char* event) {
    using Fn = void (*)(T*, const char*, bool);
    (*reinterpret_cast<Fn**>(item))[0x1e8 / 8](item, event, false);
}

static inline UnkGuiDisplayObject* AsContainer(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), fn_71011d7b84()) ? object : nullptr;
}

// The energy to show for `life`: rounded down, but up from the last of a tank.
static inline s32 ShownEnergy(f32 life, s32 tank_size) {
    s32 low = (s32)__builtin_floorf(life);
    s32 high = (s32)__builtin_ceilf(life);
    bool tank_done = low % tank_size == 0;
    if (low != high)
        return tank_done ? high : low;
    return low == 0 ? 0 : (tank_done ? low + 1 : low);
}

bool fn_71011e3b24(UnkHud_2950* hud, UnkLifeChange_l1e3b24 change) {
    auto* self = reinterpret_cast<UnkHud_l1e3b24*>(hud);
    if (self->hidden)
        return false;
    ReflectedObject** end = self->animations + self->animation_count;
    for (ReflectedObject** it = self->animations; it != end; ++it) {
        ReflectedObject* animation = *it;
        if (!animation)
            continue;
        const base::reflection::CClass* type = animation->refl_GetDynamicClass();
        // The class getter runs for its registration; the class itself is compared.
        fn_71011dda58();
        if (fn_710009d50c(type, reinterpret_cast<const base::reflection::CClass*>(
                                      g_unk_7172a0ffd0.energy_animation_class)))
            return false;
    }

    UnkPlayerLife_l1e3b24* life = reinterpret_cast<UnkPlayer_l1e3b24*>(fn_7100dec788(g_unk_7101d47310))->life;
    if (!life)
        return false;

    if (Target(self->life_label)) {
        s32 tank_size = (s32)life->tank_size;
        if (tank_size > 0) {
            char text[16];
            sprintf(text, "%i", ShownEnergy(change.life, tank_size) % tank_size);
            fn_71011ec424(Target(self->life_label), CRntString(text));
            self->life_label->target->vf_0x88();
            fn_71011cd5a0(Target(self->life_label));
        }
    }
    if (change.filled)
        SendEvent(self, "OnEnergyFill");
    else if (!self->field_0x233)
        SendEvent(self, "OnDamageReceived");
    fn_71011e3464(reinterpret_cast<UnkHud_5268*>(self), reinterpret_cast<UnkPlayerLife_5268*>(life));

    if (Target(self->tanks)) {
        s32 full = (s32)(life->current / life->tank_size);
        if (full < 0)
            full = 0;
        life->full_tanks = full;
        s32 count = self->tanks->target->count;
        s32 max = life->max_tanks;
        for (s32 i = 0; i < count; ++i) {
            UnkGuiDisplayObject* tank = AsContainer(self->tanks->target->Child(i));
            if (i < full) {
                fn_71011cdce8(tank, true);
                SendEvent(tank, "Full");
            } else if (i < max) {
                fn_71011cdce8(tank, true);
                SendEvent(tank, "Empty");
                if (!change.filled && i == full && full != self->last_tanks) {
                    SendEvent(tank, "OnDamageReceived");
                    self->last_tanks = full;
                }
            } else {
                fn_71011cdce8(tank, false);
            }
        }
        if (change.filled)
            self->last_tanks = full;
    }
    return false;
}

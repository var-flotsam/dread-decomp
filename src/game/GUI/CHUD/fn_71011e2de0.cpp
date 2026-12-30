// GUI::CHUD (unit 2751): on an Aeion change, fills the HUD's Aeion gauges to the new share of the
// maximum and fires the gauge's "OnAeionDepletion", "OnAeionFill", "OnAeionObtained" or
// "OnAeionRecharge" event.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2553.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using UnkGuiObj = UnkGuiDisplayObject;
using UnkVec2f = base::math::CVector2D;

struct UnkEnumType;
struct UnkPopUpComposition_ovb0085;

void fn_71011cfdb8(UnkGuiObj* object, const UnkVec2f* scale);
void fn_7100b6026c(UnkPopUpComposition_ovb0085* self, bool value);
extern UnkEnumType g_unk_71729f0280;  // the Aeion obtained sound's event
extern UnkEnumType g_unk_71729f0288;  // the Aeion fill sound's event

// A HUD item: its event slot (+0x1e8) plays the named animation event.
struct UnkHudItem_l1e2de0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void SendEvent(const char* event, bool flag);  // vf_0x1e8
};

// A gauge: its fill at +0x94.
struct UnkHudGauge_l1e2de0 {
    u8 pad_0x0[0x94];
    f32 fill;  // 0x94
};

template <typename T>
struct UnkHudHandle_l1e2de0 {
    u8 pad_0x0[0x10];
    T* target;  // 0x10
};

struct UnkHud_l1e2de0 {
    u8 pad_0x0[0x234];
    bool sounds;  // 0x234
    u8 pad_0x235;
    bool hidden;  // 0x236
    u8 pad_0x237[0x21];
    bool obtained;  // 0x258
    u8 pad_0x259[0x7f];
    UnkHudHandle_l1e2de0<UnkHudItem_l1e2de0>* aeion;  // 0x2d8
    UnkHudHandle_l1e2de0<UnkHudGauge_l1e2de0>* gauge;  // 0x2e0
    UnkHudHandle_l1e2de0<UnkHudGauge_l1e2de0>* gauge_2;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkHud_l1e2de0, aeion) == 0x2d8, "UnkHud_l1e2de0 layout");

// The change: the Aeion and its maximum, and whether it comes without its sound.
struct UnkAeionChange_l1e2de0 {
    f32 value;
    f32 max;
    bool silent;
};

struct UnkPlayerState_l1e2de0 {
    u8 pad_0x0[0x70];
    u32 state;  // 0x70
};
struct UnkPlayerView_l1e2de0 {
    u8 pad_0x0[0x1b8];
    UnkPlayerState_l1e2de0* field_0x1b8;
};

// The pop-up composition: the set of its listeners at +0x260.
struct UnkPopUp_l1e2de0 {
    u8 pad_0x0[0x260];
    u8 listeners[0x8];  // 0x260
};
struct UnkIngameMenu_l1e2de0 {
    u8 pad_0x0[0x230];
    void* popup_listener;  // 0x230
};

static inline UnkPopUp_l1e2de0* PopUp() {
    auto* handle = static_cast<UnkHudHandle_l1e2de0<UnkPopUp_l1e2de0>*>(g_unk_7101d47310->field_0x2258);
    return handle ? handle->target : nullptr;
}

// Moves the listener in `slot` to the pop-up's set of listeners.
static inline void Listen(void** slot, UnkPopUp_l1e2de0* popup) {
    if (*slot) {
        fn_71004567dc(*slot, slot);
        *slot = nullptr;
    }
    *slot = popup->listeners;
    fn_7100a58e80(popup->listeners, slot);
}

// Plays the event unless the change is silent or the HUD has its sounds off.
static inline void PlaySound_71011e2de0(void* owner, bool sounds, UnkEnumType* event, bool silent) {
    if (!silent && sounds)
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(event), owner);
}

bool fn_71011e2de0(UnkHud_l1e2de0* self, UnkAeionChange_l1e2de0 change) {
    auto* player = reinterpret_cast<UnkPlayerView_l1e2de0*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return true;
    if (player->field_0x1b8 && player->field_0x1b8->state == 2)
        return true;
    if (self->hidden)
        return false;
    if (!self->aeion || !self->aeion->target)
        return true;
    UnkHudItem_l1e2de0* bar = self->aeion->target;
    fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(bar), true);
    if (!self->gauge || !self->gauge->target)
        return false;
    UnkHudGauge_l1e2de0* gauge = self->gauge->target;
    f32 old = gauge->fill;
    f32 share = change.value / change.max;
    if (!(__builtin_fabsf(old - share) > 1.1920929e-7f))
        return false;
    UnkVec2f scale = {share, 1.0f};
    fn_71011cfdb8(reinterpret_cast<UnkGuiDisplayObject*>(gauge), &scale);
    if (self->gauge_2 && self->gauge_2->target) {
        scale = {share, 1.0f};
        fn_71011cfdb8(reinterpret_cast<UnkGuiDisplayObject*>(self->gauge_2->target), &scale);
    }

    if (share < 1.1920929e-7f) {
        bar->SendEvent("OnAeionDepletion", false);
    } else if (share > 0.99999988f) {
        bar->SendEvent("OnAeionFill", false);
        PlaySound_71011e2de0(self, self->sounds, &g_unk_71729f0288, change.silent);
        if (self->obtained) {
            self->obtained = false;
            auto* menu = reinterpret_cast<UnkIngameMenu_l1e2de0*>(fn_7100deac84(g_unk_7101d47310));
            Listen(&menu->popup_listener, PopUp());
            fn_7100b6026c(reinterpret_cast<UnkPopUpComposition_ovb0085*>(PopUp()), true);
        }
    } else if (share > old) {
        if (self->obtained)
            PlaySound_71011e2de0(self, self->sounds, &g_unk_71729f0280, change.silent);
        if (self->obtained)
            bar->SendEvent("OnAeionObtained", false);
        else
            bar->SendEvent("OnAeionRecharge", false);
    }
    return false;
}

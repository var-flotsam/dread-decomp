// Unit 1691: updates the boss rush screen: lays out its three buttons and locks those not earned yet, follows
// the list's mode, and after a delay shows the prompt that a rush is unlocked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkAmiiboCallback_laf0d38.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1691.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2768.h"
#include "game/UnkTypedValue.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;
using unk_static_init::UnkEnumType;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172763fe0;
extern const unk_gui::UnkColor g_unk_710164b920 __attribute__((visibility("hidden")));  // an unlocked button's
extern const unk_gui::UnkColor g_unk_7172763ff4 __attribute__((visibility("hidden")));  // a locked button's
extern UnkEnumType g_unk_71729f0290;  // The unlock prompt's sound event.

struct UnkBossRushScreen_lb4bd80;

void fn_7100b4cc58(UnkBossRushScreen_lb4bd80* self);  // What an unlocked button does.
char* fn_7100b4cc3c(char* p0);
void fn_7100b6026c(UnkPopUpComposition_ovb0085* self, bool value);

struct UnkBossRushButton_lb4bd80 {
    u8 pad_0x0[0x290];
    UnkBossRushScreen_lb4bd80* activated_context;            // 0x290
    void (*activated_callback)(UnkBossRushScreen_lb4bd80*);  // 0x298
    u8 locked;                                               // 0x2a0

    void SetY(f32 y) { fn_71011ccd20(reinterpret_cast<UnkGuiDisplayObject*>(this), y); }
    void SetColor(const unk_gui::UnkColor& color) {
        unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(this), color, 1);
    }
    void SetActivated(UnkBossRushScreen_lb4bd80* context, void (*callback)(UnkBossRushScreen_lb4bd80*)) {
        activated_context = context;
        activated_callback = callback;
    }
};
static_assert(__builtin_offsetof(UnkBossRushButton_lb4bd80, locked) == 0x2a0, "UnkBossRushButton_lb4bd80 layout");

struct UnkBossRushList_lb4bd80 {
    u8 pad_0x0[0x244];
    u32 selected;  // 0x244
};

struct UnkBossRushScreen_lb4bd80 {
    u8 pad_0x0[0x10];
    u32 mode;   // 0x10
    u32 level;  // 0x14
    u8 pad_0x18[8];
    UnkBossRushList_lb4bd80* list;           // 0x20
    UnkBossRushButton_lb4bd80* boss_rush;    // 0x28
    UnkBossRushButton_lb4bd80* dread_rush;   // 0x30
    UnkBossRushButton_lb4bd80* survival;     // 0x38
    u8 pad_0x40[0x94];
    f32 prompt_delay;                     // 0xd4: negative once the prompt is done
    base::snd::SoundHandle prompt_sound;  // 0xd8
};
static_assert(__builtin_offsetof(UnkBossRushScreen_lb4bd80, prompt_sound) == 0xd8, "UnkBossRushScreen_lb4bd80 layout");

struct UnkMainMenu_lb4bd80 {
    u8 pad_0x0[0x268];
    void* screen;  // 0x268
    u8 pad_0x270[0x2d0];
    ReflectedObject* popup;  // 0x540
};

static inline UnkUserDataOwner* GetUserDataOwner() {
    if (!g_unk_7101d47308) {
        UnkUserDataOwner* owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return g_unk_7101d47308;
}

static inline void StoreFlag(CBlackboard* data, const CStrId& section_id, UnkPropertyName* name, const bool& value) {
    if (CBlackboard::CSection* section = fn_71010472e0(data, section_id)) {
        if (!data->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = const_cast<bool*>(&value);
            fn_7100332c80(section, name, &v);
        }
    }
}

static inline ReflectedObject* AsPopUp(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100b5e368()) ? object : nullptr;
}

static inline bool IsPlaying(const base::snd::SoundHandle& handle) {
    return handle.ref && handle.ref->serial == handle.serial && handle.serial != -1 && handle.ref->object;
}

void fn_7100b4bd80(UnkBossRushScreen_lb4bd80* self, UnkMainMenu_lb4bd80* menu, f32 dt) {
    f32 y = 0.0f;
    if (self->boss_rush) {
        self->boss_rush->SetY(y);
        y += 0.1f;
        if (fn_7100dc8b88(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570))) {
            self->boss_rush->SetColor(g_unk_710164b920);
            self->boss_rush->locked = false;
            self->boss_rush->SetActivated(self, fn_7100b4cc58);
        } else {
            self->boss_rush->SetColor(g_unk_7172763ff4);
            self->boss_rush->locked = true;
        }
    }
    if (self->survival) {
        self->survival->SetY(y);
        y += 0.1f;
        if (fn_7100dc8d30(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570))) {
            self->survival->SetColor(g_unk_710164b920);
            self->survival->locked = false;
            self->survival->SetActivated(self, fn_7100b4cc58);
        } else {
            self->survival->SetColor(g_unk_7172763ff4);
            self->survival->locked = true;
        }
    }
    if (self->dread_rush) {
        self->dread_rush->SetY(y);
        if (fn_7100dc8c5c(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570))) {
            self->dread_rush->SetColor(g_unk_710164b920);
            self->dread_rush->locked = false;
            self->dread_rush->SetActivated(self, fn_7100b4cc58);
        } else {
            self->dread_rush->SetColor(g_unk_7172763ff4);
            self->dread_rush->locked = true;
        }
    }

    const UnkBossRushList_lb4bd80* list = self->list;
    if (self->mode != list->selected) {
        self->mode = list->selected;
        g_unk_7172763fc4 = self->mode;
    }
    fn_7100b4b4a8(reinterpret_cast<char*>(self));

    // A level was picked (13 is none): starts the rush once the screen effect is over.
    if (self->level != 13 && !fn_7101053a98(g_unk_7101d47310->field_0x1040)) {
        fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763fe0);
        switch (self->mode) {
        case 0:
            fn_7100dcc404(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570), false, false, self->level);
            break;
        case 2:
            fn_7100dcc404(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570), true, false, self->level);
            break;
        case 1:
            fn_7100dcc404(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570), false, true, 0);
            break;
        }
        self->level = 13;
    }

    if (self->prompt_delay > 0.0f) {
        self->prompt_delay -= dt;
        if (self->prompt_delay <= 0.0f) {
            self->prompt_delay = 0.0f;
            CBlackboard* data = fn_710120384c(GetUserDataOwner());
            CStrId section_id("USER_DATA", true);
            bool show = false;
            if (CBlackboard::CSection* section = fn_7101047270(data, section_id))
                fn_710006d11c(section, reinterpret_cast<const CStrId*>(&g_unk_71727bd298), &show);
            if (show) {
                StoreFlag(data, section_id, reinterpret_cast<UnkPropertyName*>(&g_unk_71727bd298), false);
                fn_7101203854(GetUserDataOwner());
                fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763fe0);
                self->prompt_sound =
                    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0290), menu->screen);
                ReflectedObject* popup = AsPopUp(menu->popup);
                fn_7100b5fd9c(
                    reinterpret_cast<UnkAmiiboMessages_laf0d38*>(popup),
                    CStrId("#GUI_BOSSRUSH_FILESELECT_PROMPT_ETERNALRUSHUNLOCK", true),
                    UnkAmiiboCallback_laf0d38(reinterpret_cast<UnkAmiiboComposition_laf0d38*>(self),
                                              reinterpret_cast<void (*)(UnkAmiiboComposition_laf0d38*)>(fn_7100b4cc3c)),
                    false, false);
            }
        }
    } else if (self->prompt_delay == 0.0f) {
        if (!IsPlaying(self->prompt_sound)) {
            self->prompt_delay = -1.0f;
            fn_7100b6026c(reinterpret_cast<UnkPopUpComposition_ovb0085*>(AsPopUp(menu->popup)), true);
        }
    }
}

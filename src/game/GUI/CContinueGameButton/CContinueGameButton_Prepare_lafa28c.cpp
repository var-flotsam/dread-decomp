// GUI::CContinueGameButton's unit: continues the game once nothing is left to ask. The button remembers a
// value of the current profile's save slot (+0x2a4); over the in-game menu it sends that menu a kind-0x12
// event, puts it in state 1 and continues with the player's life, and otherwise it starts a fade and waits
// (+0x2a2).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CIngameMenu.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkContinueGameButton_ovb0134;
struct UnkContinueGameButton_lafa6ec;

// The button, as this function sees it.
struct UnkContinueGameButton_lafa28c {
    u8 pad_0x0[0x2a2];
    bool waiting;  // 0x2a2
    u8 pad_0x2a3;
    f32 field_0x2a4;
};

// What a slot's data says about the save.
struct UnkSaveSlotInfo_lafa28c {
    bool valid;
    u8 pad_0x1[0x3];
    f32 field_0x4;
};

// The copy of a slot's entry, read through that view.
struct UnkSaveSlotCopy_lafa28c : UnkSaveSlotEntryCopy {
    using UnkSaveSlotEntryCopy::UnkSaveSlotEntryCopy;
    UnkSaveSlotInfo_lafa28c* operator->() { return reinterpret_cast<UnkSaveSlotInfo_lafa28c*>(storage); }
};

// The game manager's current profile name.
struct UnkGameManagerProfile_lafa28c {
    u8 pad_0x0[0x7f0];
    CRntString profile;  // 0x7f0
};

struct UnkPlayerLife_lafa28c {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
};

// The in-game menu, as this unit sees it.
struct UnkLoadCheckPointMenu_ovb0118 {
    void** vtable;
    u8 pad_0x8[0x2d4];
    bool busy;  // 0x2dc

    void vf_0xb8(UnkGuiEvent* event) {
        reinterpret_cast<void (*)(UnkLoadCheckPointMenu_ovb0118*, UnkGuiEvent*)>(vtable[0xb8 / 8])(this, event);
    }
};

bool fn_7100b30d70(UnkLoadCheckPointMenu_ovb0118* menu, bool flag);
void fn_7100afa6ec(UnkContinueGameButton_lafa6ec* self);

__attribute__((visibility("hidden"))) extern CStrId g_unk_717275cfa0;  // The key the GUI root's list gets.

static inline bool Equal(const CRntString& a, const CRntString& b) {
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&a), reinterpret_cast<const UnkCompared_0x30*>(&b));
}

void fn_7100afa28c(UnkContinueGameButton_ovb0134* button) {
    auto* self = reinterpret_cast<UnkContinueGameButton_lafa28c*>(button);
    auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
    if (!menu)
        return;

    const CRntString& profile_name = reinterpret_cast<UnkGameManagerProfile_lafa28c*>(g_unk_7101d47310)->profile;
    u32 slot;
    if (Equal(profile_name, fn_7100df703c(0)))
        slot = 0;
    else if (Equal(profile_name, fn_7100df703c(1)))
        slot = 1;
    else if (Equal(profile_name, fn_7100df703c(2)))
        slot = 2;
    else
        slot = 0;
    UnkSaveSlotCopy_lafa28c info(menu->GetSlot(slot).entry);
    self->field_0x2a4 = info->field_0x4;

    if (UnkIngameMenu* found = fn_7100deac84(g_unk_7101d47310)) {
        auto* object = reinterpret_cast<base::reflection::ReflectedObject*>(found);
        UnkLoadCheckPointMenu_ovb0118* ingame_menu =
            fn_710009d50c(object->refl_GetDynamicClass(), fn_7100b2c064())
                ? reinterpret_cast<UnkLoadCheckPointMenu_ovb0118*>(object)
                : nullptr;
        ingame_menu->busy = true;
        UnkGuiEvent event;
        s32 kind = 0x12;
        fn_710120235c(&event, reinterpret_cast<UnkGuiDisplayObject*>(self), &kind, nullptr);
        ingame_menu->vf_0xb8(&event);
        fn_7100b30d70(ingame_menu, true);
        fn_7100b2eaac(reinterpret_cast<UnkStateOwner*>(ingame_menu), 1, true, true);
        ingame_menu->busy = false;

        auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
        self->field_0x2a4 = reinterpret_cast<UnkPlayerLife_lafa28c*>(player->field_0x1c0)->life;
        fn_7100afa6ec(reinterpret_cast<UnkContinueGameButton_lafa6ec*>(self));
        fn_7101202488(&event);
    } else {
        void* effects = g_unk_7101d47310->field_0x1040;
        base::math::Vector3 black(0.0f, 0.0f, 0.0f);
        fn_7101053850(effects, reinterpret_cast<const UnkVec_710048a194*>(&black), true, 2.0f, 1.0f);
        fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_717275cfa0);
        self->waiting = true;
    }
}

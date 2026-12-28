// Unit 2726 (the in-game menu's): makes sure the compositions the game manager refers to exist (the pop-up, the
// transport prompt, the dialog, the tutorial and the subtitles). A missing one is loaded by name, hidden, put at
// the back of the GUI root's menu and handed to the manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntString;

const base::reflection::CClass* fn_7100b84da8();  // GUI::CSubtitleComposition::refl_GetClass
const base::reflection::CClass* fn_7100b88a6c();  // GUI::CTutorialComposition::refl_GetClass

struct UnkMenuSkip_l18abf0;
void fn_710118abf0(UnkMenuSkip_l18abf0* self);

// Hand a composition to the game manager.
void fn_7100e02c10(UnkGameManager* manager, UnkGuiDisplayObject* object);  // the pop-up
void fn_7100e02d54(UnkGameManager* manager, UnkGuiDisplayObject* object);  // the transport prompt
void fn_7100e02e98(UnkGameManager* manager, UnkGuiDisplayObject* object);  // the dialog
void fn_7100e03120(UnkGameManager* manager, UnkGuiDisplayObject* object);  // the tutorial
void fn_7100e03264(UnkGameManager* manager, UnkGuiDisplayObject* object);  // the subtitles

struct UnkPopUpComposition_b5ea20;
void fn_7100b5ea20(UnkPopUpComposition_b5ea20* self);
void fn_7100b017fc(UnkGuiDisplayObject* dialog);

struct UnkCompositionRef_l187644 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

// The game manager's references to the compositions.
struct UnkManagerCompositions_l187644 {
    u8 pad_0x0[0x2250];
    UnkCompositionRef_l187644* transport_prompt;  // 0x2250
    UnkCompositionRef_l187644* pop_up;            // 0x2258
    UnkCompositionRef_l187644* dialog;            // 0x2260
    u8 pad_0x2268[0x8];
    UnkCompositionRef_l187644* tutorial;   // 0x2270
    UnkCompositionRef_l187644* subtitles;  // 0x2278
};
static_assert(__builtin_offsetof(UnkManagerCompositions_l187644, subtitles) == 0x2278, "layout");

static inline UnkManagerCompositions_l187644* Compositions() {
    return reinterpret_cast<UnkManagerCompositions_l187644*>(g_unk_7101d47310);
}

static inline UnkGuiDisplayObject* Get(UnkCompositionRef_l187644* ref) {
    return ref ? ref->target : nullptr;
}

// `object` when it is of the getter's class, else null.
template <const base::reflection::CClass* (*GetClass)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), GetClass()) ? object : nullptr;
}

template <const base::reflection::CClass* (*GetClass)()>
static inline UnkGuiDisplayObject* Load(const char* name) {
    return As<GetClass>(fn_71011b69d8(g_unk_717271e8f8, CRntString(name)).Get());
}

static inline void CallVf78(UnkGuiDisplayObject* object, s32 a, bool b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, bool)>(vtable[0x78 / 8])(object, a, b);
}

// Hides a loaded composition and adds it to the root's menu.
static inline void AddHidden(UnkGuiDisplayObject* composition) {
    fn_71011cdce8(composition, false);
    fn_71011cf2a4(composition, false);
    fn_71011cf364(composition, -1);
    CallVf78(composition, -2000, true);
    fn_71011cde44(composition, 2);
    fn_71011d968c(g_unk_717271e8f8->root_object, composition);
}

void fn_7101187644(char* self) {
    fn_710118abf0(reinterpret_cast<UnkMenuSkip_l18abf0*>(self));

    if (!Get(Compositions()->pop_up)) {
        if (UnkGuiDisplayObject* pop_up = Load<fn_7100b5e368>("PopUpComposition")) {
            AddHidden(pop_up);
            fn_7100e02c10(g_unk_7101d47310, pop_up);
            fn_7100b5ea20(reinterpret_cast<UnkPopUpComposition_b5ea20*>(pop_up));
        }
    }
    if (!Get(Compositions()->transport_prompt)) {
        if (UnkGuiDisplayObject* prompt = Load<fn_7100b5e368>("TransportPromptComposition")) {
            AddHidden(prompt);
            fn_7100e02d54(g_unk_7101d47310, prompt);
            fn_7100b5ea20(reinterpret_cast<UnkPopUpComposition_b5ea20*>(prompt));
        }
    }
    if (!Get(Compositions()->dialog)) {
        if (UnkGuiDisplayObject* dialog = Load<fn_7100b01160>("DialogComposition")) {
            AddHidden(dialog);
            fn_7100e02e98(g_unk_7101d47310, dialog);
            fn_7100b017fc(dialog);
        }
    }
    if (!Get(Compositions()->tutorial)) {
        if (UnkGuiDisplayObject* tutorial = Load<fn_7100b88a6c>("TutorialComposition")) {
            AddHidden(tutorial);
            fn_7100e03120(g_unk_7101d47310, tutorial);
        }
    }
    if (!Get(Compositions()->subtitles)) {
        if (UnkGuiDisplayObject* subtitles = Load<fn_7100b84da8>("SubtitleComposition")) {
            AddHidden(subtitles);
            fn_7100e03264(g_unk_7101d47310, subtitles);
        }
    }

    fn_71011b6b5c(g_unk_717271e8f8, 0);
}

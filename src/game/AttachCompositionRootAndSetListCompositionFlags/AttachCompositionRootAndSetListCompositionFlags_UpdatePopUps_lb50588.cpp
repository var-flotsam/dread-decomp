// Unit 1698 (tools/tu_map.py): the update of the GUI screen that announces unlocked modes. Once its delay has run
// out, each "Show...PopUp" flag of the user data that is set is cleared and its pop-up opened with a sound; when
// that sound has ended, the pop-up's prompt is shown.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2768.h"
#include "game/UnkTypedValue.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CStrId;
using unk_static_init::UnkEnumType;

void fn_7100b6026c(UnkPopUpComposition_ovb0085* self, bool value);

extern UnkEnumType g_unk_71729f0290;  // The unlock pop-up's sound event.
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172764688;

struct UnkPopUpScreen_lb50588 {
    void** vtable;
    UnkGuiDisplayObject* root;  // 0x8
    f32 delay;                  // 0x10: time shown before the pop-ups, negative when stopped
    f32 field_0x14;             // 0x14: counts down
    bool waiting;               // 0x18: a pop-up's sound is playing
    u8 pad_0x19[0x7];
    base::snd::SoundHandle sound;  // 0x20
};

struct UnkPopUpOwner_lb50588 {
    u8 pad_0x0[0x268];
    UnkGuiDisplayObject* root;  // 0x268
    u8 pad_0x270[0x540 - 0x270];
    UnkGuiDisplayObject* popup;  // 0x540
};
static_assert(__builtin_offsetof(UnkPopUpOwner_lb50588, popup) == 0x540, "layout");

static inline UnkUserDataOwner* GetOwner() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return owner;
}

// Leaves `out` as it was when the flag is missing.
static inline void ReadFlag(CBlackboard* data, const CStrId& section_id, const CStrId& name, bool* out) {
    if (CBlackboard::CSection* section = fn_7101047270(data, section_id))
        fn_710006d11c(section, &name, out);
}

static inline void StoreFlag(CBlackboard* data, const CStrId& section_id, const CStrId& name, const bool& value) {
    if (CBlackboard::CSection* section = fn_71010472e0(data, section_id)) {
        if (!data->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = const_cast<bool*>(&value);
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

// The object when it is of the class `Type` returns (or derives from it), else null.
template <const base::reflection::CClass* (*Type)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* o) {
    return o && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(o->GetClass()),
                              reinterpret_cast<const base::reflection::CType*>(Type()))
               ? o
               : nullptr;
}

static inline void SetPopUpText(UnkGuiDisplayObject* popup, const CStrId& text) {
    fn_7100b5fd6c(popup, const_cast<base::global::StringPoolEntry**>(&text.data), &g_empty_str_id, false, false);
}

// Tells the user data's owner that a flag was cleared.
static inline void SaveUserData() {
    fn_7101203854(GetOwner());
}

// Starts the pop-up's sound; its prompt waits for the end of it.
static inline void StartPopUp(UnkPopUpScreen_lb50588* self, UnkPopUpOwner_lb50588* owner) {
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172764688);
    self->waiting = true;
    self->sound = fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0290), owner->root);
}

void fn_7100b50588(UnkPopUpScreen_lb50588* self, UnkPopUpOwner_lb50588* owner, f32 dt) {
    if (self->field_0x14 >= 0.0f)
        self->field_0x14 -= dt;
    if (self->delay >= 0.0f) {
        self->delay += dt;
        if (self->delay >= 0.3f) {
            self->delay = -1.0f;
            CBlackboard* data = fn_710120384c(GetOwner());
            CStrId section("USER_DATA", true);
            {
                bool shown = false;
                ReadFlag(data, section, CStrId("ShowEasyModePopUp", true), &shown);
                if (shown) {
                    StoreFlag(data, section, CStrId("ShowEasyModePopUp", true), false);
                    SaveUserData();
                    StartPopUp(self, owner);
                    SetPopUpText(As<fn_7100b5e368>(owner->popup), CStrId("#GUI_FILESELECT_PROMPT_EASYMODEUNLOCK", true));
                }
            }
            {
                bool shown = false;
                ReadFlag(data, section, CStrId("ShowHardModePopUp", true), &shown);
                if (shown) {
                    StoreFlag(data, section, CStrId("ShowHardModePopUp", true), false);
                    SaveUserData();
                    StartPopUp(self, owner);
                    SetPopUpText(As<fn_7100b5e368>(owner->popup), CStrId("#GUI_FILESELECT_PROMPT_HARDMODEUNLOCK", true));
                }
            }
            {
                bool shown = false;
                ReadFlag(data, section, CStrId("ShowExpertModePopUp", true), &shown);
                if (shown) {
                    StoreFlag(data, section, CStrId("ShowExpertModePopUp", true), false);
                    SaveUserData();
                    StartPopUp(self, owner);
                    SetPopUpText(As<fn_7100b5e368>(owner->popup), CStrId("#GUI_FILESELECT_PROMPT_EXPERTMODEUNLOCK", true));
                }
            }
            {
                bool shown = false;
                ReadFlag(data, section, static_cast<const CStrId&>(g_unk_71727bd268), &shown);
                if (shown) {
                    StoreFlag(data, section, static_cast<const CStrId&>(g_unk_71727bd268), false);
                    SaveUserData();
                    StartPopUp(self, owner);
                    SetPopUpText(As<fn_7100b5e368>(owner->popup), CStrId("#GUI_BOSSRUSH_FILESELECT_PROMPT_BOSSRUSHUNLOCK", true));
                }
            }
            {
                bool shown = false;
                ReadFlag(data, section, static_cast<const CStrId&>(g_unk_71727bd280), &shown);
                if (shown) {
                    StoreFlag(data, section, static_cast<const CStrId&>(g_unk_71727bd280), false);
                    SaveUserData();
                    StartPopUp(self, owner);
                    SetPopUpText(As<fn_7100b5e368>(owner->popup), CStrId("#GUI_BOSSRUSH_FILESELECT_PROMPT_DREADRUSHUNLOCK", true));
                }
            }
            {
                bool shown = false;
                ReadFlag(data, section, static_cast<const CStrId&>(g_unk_71727bd298), &shown);
                if (shown) {
                    StoreFlag(data, section, static_cast<const CStrId&>(g_unk_71727bd298), false);
                    SaveUserData();
                    StartPopUp(self, owner);
                    SetPopUpText(As<fn_7100b5e368>(owner->popup), CStrId("#GUI_BOSSRUSH_FILESELECT_PROMPT_ETERNALRUSHUNLOCK", true));
                }
            }
        }
    }
    if (self->waiting && !self->sound.Get()) {
        self->waiting = false;
        fn_7100b6026c(reinterpret_cast<UnkPopUpComposition_ovb0085*>(As<fn_7100b5e368>(owner->popup)), true);
    }
}

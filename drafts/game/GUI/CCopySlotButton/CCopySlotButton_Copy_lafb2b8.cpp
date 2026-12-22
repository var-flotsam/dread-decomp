// GUI::CCopySlotButton's unit (tools/tu_map.py unit 1658): pressing the button plays its sound and copies the
// source save slot to the target one; on success it marks both slots in the main menu and clears the main
// menu's string at +0x288. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::ReflectedObject;

extern unk_static_init::UnkEnumType g_unk_71729f01e0;  // The copy button's sound event.

s32 fn_7100df7528(UnkGameManager* manager, const CRntString& scenario, const CRntString& name);

struct UnkCopySlotButton {
    u8 pad_0x0[0x2c0];
    s32 source;  // 0x2c0
    s32 target;  // 0x2c4
};

// A main menu slot.
struct UnkMenuSlot_lafb2b8 {
    bool marked;
    u8 pad_0x1[0x4f];
};

// The menu slots of one save slot.
struct UnkSlotGroup_lafb2b8 {
    UnkMenuSlot_lafb2b8 slots[4];
};

struct UnkSlotMenu_lafb2b8 {
    u8 pad_0x0[0xb0];
    UnkSlotGroup_lafb2b8 groups[3];  // 0xb0

    // Save slot `index`'s group (the first for an unknown index).
    UnkSlotGroup_lafb2b8* Group(s8 index) {
        u32 i = index;
        return i < 3 ? &groups[i] : &groups[0];
    }
};

struct UnkMainMenu_lafb2b8 {
    u8 pad_0x0[0x288];
    CRntString selected;  // 0x288
};

// Sets `dst` to a copy of `value`.
static inline void SetString(CRntString& dst, CRntString value) { CRntString_Assign(&dst, &value); }

void fn_7100afb2b8(UnkCopySlotButton* self) {
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f01e0), self);
    CRntString source = fn_7100df703c(self->source);
    CRntString target = fn_7100df703c(self->target);
    if (fn_7100df7528(g_unk_7101d47310, source, target) != 0)
        return;
    if (auto* menu = reinterpret_cast<UnkSlotMenu_lafb2b8*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")))) {
        menu->Group(self->source)->slots[1].marked = true;
        menu->Group(self->target)->slots[1].marked = true;
    }
    ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (menu && fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()))
        SetString(reinterpret_cast<UnkMainMenu_lafb2b8*>(menu)->selected, g_empty_rnt_string);
}

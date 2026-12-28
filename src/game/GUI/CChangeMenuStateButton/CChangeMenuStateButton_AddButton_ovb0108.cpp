// GUI::CChangeMenuStateButton's unit (tools/tu_map.py): adds a button to a paged list. The button is
// created from the template at +0x258 (fn_71011b63c4); when it is a GUI::CButton it is named
// "Button_<n>" after the list's count, shown, placed one step (its +0x90) per entry down the list,
// given the template's value (+0x140, or +0x13c when unset) through its vtable slot 0x78, and added
// to the list (+0x250, fn_71011d968c). Returns the button, or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_aca57c/UnkBufferString.h"
#include "../../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkButtonList_ovb0108.h"
#include "game/UnkButtonScreen_ovb0108.h"
#include "game/UnkButtonTemplate_ovb0108.h"
#include "game/UnkButton_ovb0108.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

using UnkButtonName_ovb0108 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

// A string id built from a string (fn_7100000850).
struct UnkButtonId_ovb0108 {
    StringPoolEntry* data;

    explicit UnkButtonId_ovb0108(const CRntString& str) {
        CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(this), str, true);
    }
    ~UnkButtonId_ovb0108() { reinterpret_cast<CStrId*>(this)->~CStrId(); }
};

UnkGuiDisplayObject* fn_7100af59bc(UnkButtonScreen_ovb0108* self) {
    UnkGuiDisplayObject* obj = fn_71011b63c4(g_unk_717271e8f8, self->button_def);
    if (!obj)
        return nullptr;
    if (!fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(obj->GetClass()),
                       reinterpret_cast<const base::reflection::CType*>(fn_71011be400())))
        return nullptr;
    auto* button = reinterpret_cast<UnkButton_ovb0108*>(obj);
    s32 index = self->list->count;
    UnkButtonName_ovb0108 name("Button_");
    fn_710007f634(&name, index);
    button->vf_0x1d8(self->button_def->field_0x28);
    {
        UnkButtonId_ovb0108 id(*name.Str());
        button->name = reinterpret_cast<const CStrId&>(id);
    }
    fn_71011cdce8(obj, true);
    fn_71011cc940(obj, 0.0f);
    unk_gui::fn_71011ccb28(obj, button->step * (f32)index);
    s32 value = self->button_def->value;
    if (value == 0x7fffffff)
        value = self->button_def->default_value;
    button->vf_0x78(value, true);
    fn_71011c0158(obj);
    fn_71011d968c(reinterpret_cast<UnkGuiDisplayObject*>(self->list), obj);
    return obj;
}

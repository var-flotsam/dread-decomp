// GUI::CList unit (tools/tu_map.py unit 2759): "right" pressed on the list. A list with bDebugBehaviour set
// raises a kind-0x11 event naming the selected entry and "Right"; otherwise the selected button steps
// its label.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/PropertyBagS7.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/GUI/UnkButtonSlot_0x270.h"
#include "game/GUI/UnkList_7101200c78.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkTU1674.h"
#include "reflected/GUI/CButton.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiEventData_ovb0182;
struct UnkList_l201054;
struct UnkButtonLabels_l1c06a4;

// The entry as a button, or null when it is not one.
static inline GUI::CButton* AsButton(UnkGuiDisplayObject* item) {
    if (item && fn_710009d50c(item->GetClass(), fn_71011be400()))
        return reinterpret_cast<GUI::CButton*>(item);
    return nullptr;
}

// An id's text, counting the read.
inline const char* Text(const CStrId& id) {
    ++id.data->reads;
    const char* text = id.data->string.data;
    return text ? text : g_empty_text;
}

void fn_7101201054(UnkList_l201054* self_) {
    auto* self = reinterpret_cast<UnkList_7101200c78*>(self_);
    if (self->count == 0)
        return;
    if (self->field_0x244 < 0)
        self->field_0x244 = 0;
    GUI::CButton* button = AsButton(self->LinkAt(self->field_0x244)->item);
    if (self->bDebugBehaviour) {
        PropertyBag bag;
        fn_710050e4dc(&bag, GameManagerIdTable().field_0x1f60, Text(button->sID));
        {
            const CStrId& key = GameManagerIdTable().field_0x658;
            base::UnkNamedEntry direction;
            CRntString_ConstructFromCString(&direction, "Right");
            const char* text = reinterpret_cast<base::global::CRntString*>(&direction)->data;
            fn_710050e4dc(&bag, key, text ? text : g_empty_text);
            CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(&direction));
        }
        s32 kind = 0x11;
        UnkGuiEvent ev;
        fn_710120235c(&ev, reinterpret_cast<UnkGuiDisplayObject*>(self), &kind, &bag);
        DispatchEventToHandlersForKey(self->field_0xb8, reinterpret_cast<UnkGuiEventData_ovb0182*>(&ev));
        fn_7101202488(&ev);
        return;
    }
    if (!button)
        return;
    if (button->sRightNeighbour.data == &g_string_pool->empty) {
        CallButtonSlot_0x270(button, 1);
        return;
    }
    if (fn_71011c06a4(reinterpret_cast<UnkButtonLabels_l1c06a4*>(button), 2)) {
        self->field_0x248 = self->field_0x244;
        fn_71011bf744(reinterpret_cast<UnkGuiButtonIds*>(button), 2);
    }
}

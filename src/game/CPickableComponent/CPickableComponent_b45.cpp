// CPickableComponent's unit (tools/tu_map.py): when the definition's (+0x90) id at +0x60 is not the
// empty string id, hands it with the component's on_picked_up_callback (+0x40) to fn_7100b5fd6c on the object at +0x10
// of the game manager's +0x2258 entry (null without one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkPickableDef_b45a2 {
    u8 pad_0x0[0x60];
    base::global::StringPoolEntry* sOnPickCaption;
};

struct UnkPickableEntry_b45a2 {
    u8 pad_0x0[0x10];
    void* object;
};


struct UnkPickableComponent_b45a2 {
    u8 pad_0x0[0x40];
    u8 on_picked_up_callback[0x50];
    UnkPickableDef_b45a2* def;  // 0x90
};

void CPickableComponent_SendOnPickCaption(UnkPickableComponent_b45a2* self) {
    base::global::StringPoolEntry** text = &self->def->sOnPickCaption;
    if (*text != &g_string_pool->empty) {
        auto* entry = static_cast<UnkPickableEntry_b45a2*>(g_unk_7101d47310->field_0x2258);
        fn_7100b5fd6c(entry ? entry->object : nullptr, text, self->on_picked_up_callback, true, false);
    }
}

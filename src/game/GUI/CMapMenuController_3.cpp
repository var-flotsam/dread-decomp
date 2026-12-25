// The GUI::CMapMenuController unit (tools/tu_map.py, unit 1689): changes the marker under the cursor
// (fn_7100b43b30), sets the flag at +0x4b4 and, when the id is empty, runs fn_7100eb7358 on the
// object at +0x618.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CStrId.h"
#include "game/UnkTU1689.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenuController_b3d16c {
    u8 pad_0x0[0x4b4];
    bool field_0x4b4;
    u8 pad_0x4b5[0x163];
    u8 field_0x618[1];
};

void fn_7100b3d16c(UnkMapMenuController_b3d16c* self, const CStrId* id, u32 item_index) {
    fn_7100b43b30(reinterpret_cast<UnkMapMenuController*>(self), id, item_index);
    self->field_0x4b4 = true;
    if (id->data == &g_string_pool->empty)
        unk_gui::fn_7100eb7358(self->field_0x618, 0, 1);
}

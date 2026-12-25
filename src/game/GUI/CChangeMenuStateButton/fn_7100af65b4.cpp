// Puts an object's state index in a property bag and sends it to the GUI root as a message
// (built by fn_710120235c around the object's target).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/PropertyBagS7.h"
#include "game/GUI/CButton.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiRoot.h"

using base::global::CStrId;

struct UnkObj_7100af65b4 {
    u8 unk_0x0[0x2a4];
    u32 field_0x2a4;
};

struct UnkMsg_7100af65b4 : UnkGuiEvent {
    UnkMsg_7100af65b4(UnkGuiDisplayObject* target, const s32& kind, PropertyBag* bag) { fn_710120235c(this, target, &kind, bag); }
    ~UnkMsg_7100af65b4() { fn_7101202488(this); }
};

void CChangeMenuStateButton_SendNewStateIdxMessage(UnkObj_7100af65b4* self) {
    PropertyBag bag;
    fn_7100aa3b9c(&bag, CStrId("StateIdx", true), self->field_0x2a4);
    UnkMsg_7100af65b4 msg(fn_71011c068c(self), 4, &bag);
    fn_71011b6e0c(g_unk_717271e8f8, &msg);
}

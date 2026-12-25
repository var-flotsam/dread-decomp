// GUI::CPowerDescriptionButton's unit (tools/tu_map.py unit 1710): the label name's setter (fn_7100b62f9c: the
// string id at +0x308, shown on the button's label and refreshed when not empty) and the destructor
// (fn_7100b6308c: the two ids, the two strings, then GUI::CButton's destructor fn_71011bf1a4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CPowerDescriptionButton.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

using UnkGuiObj = UnkGuiDisplayObject;
struct UnkMissionLogButton_ovb0079;

struct UnkPowerDescriptionButton_ovb0097 {
    char* vtable;
    u8 base_0x8[0x2a0];
    CRntString sPowerName;
    CRntString sPowerDescription;
    union {
        CStrId sLabelName;  // 0x308
        base::UnkStrIdMember sLabelName_member;
    };
    union {
        base::UnkStrIdMember field_0x310;
    };
};
static_assert(__builtin_offsetof(UnkPowerDescriptionButton_ovb0097, field_0x310) == 0x310, "layout");

static inline UnkGuiObj* Label(UnkPowerDescriptionButton_ovb0097* self) {
    return fn_71011c08dc(reinterpret_cast<UnkMissionLogButton_ovb0079*>(self));
}

void fn_7100b62f9c(UnkPowerDescriptionButton_ovb0097* self, const CStrId* text) {
    self->sLabelName = *text;
    if (self->sLabelName.data != &g_string_pool->empty) {
        fn_71011ecfbc(static_cast<UnkGuiLabel*>(Label(self)), reinterpret_cast<const char32_t*>(&self->sLabelName));
        fn_71011cd5a0(Label(self));
    }
}

void fn_7100b6308c(UnkPowerDescriptionButton_ovb0097* self) {
    self->vtable = g_unk_7101a9dcb0 + 0x10;
    self->field_0x310.~UnkStrIdMemberOf();
    self->sLabelName_member.~UnkStrIdMemberOf();
    CRntString_Destroy(&self->sPowerDescription);
    CRntString_Destroy(&self->sPowerName);
    fn_71011bf1a4(reinterpret_cast<char*>(self));
}

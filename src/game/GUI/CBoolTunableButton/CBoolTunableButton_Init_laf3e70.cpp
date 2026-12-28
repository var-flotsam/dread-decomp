// GUI::CBoolTunableButton's setup (after its base step fn_71011bfd28): creates the "TunableLabel" label,
// keeps it at +0x2a8, shows it in the digital_medium font, adds it to the button and writes the value
// ("true" or "false") into it; then calls the script function named at +0x2c8 with the value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkStruct_71011ebdb4;
struct UnkMissionLogButton_ovb0079;
struct UnkRumbleTunableButton_ovb0085;

static_assert(__builtin_offsetof(UnkTunableLabelView_b0266, field_0x188) == 0x188, "layout");

struct UnkBoolTunableButton_laf3e70 {
    u8 pad_0x0[0x2a8];
    UnkGuiDisplayObject* label;  // 0x2a8
    bool value;                  // 0x2b0
    u8 pad_0x2b1[0x17];
    CStrId on_change;  // 0x2c8: the script function told of the value
};
static_assert(__builtin_offsetof(UnkBoolTunableButton_laf3e70, on_change) == 0x2c8, "layout");

void CBoolTunableButton_InitTunableLabel(UnkBoolTunableButton_laf3e70* self) {
    fn_71011bfd28(reinterpret_cast<UnkRumbleTunableButton_ovb0085*>(self));
    UnkGuiRoot* root = g_unk_717271e8f8;
    {
        CStrId id("TunableLabel", true);
        auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
        fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
        if (label) {
            label->vf_0x18();
            auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(label);
            v->name = id;
            if (!v->field_0x187 &&
                (v->field_0x188 || v->field_0x184 ||
                 (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
                fn_71011b5598(root, label);
        }
        self->label = label;
    }
    fn_71011cdce8(self->label, true);
    {
        UnkGuiDisplayObject* label = self->label;
        CStrId font("digital_medium", true);
        CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
    }
    fn_71011d0088(self->label, false);
    fn_71011ed018(static_cast<UnkGuiLabel*>(self->label), 2);
    fn_71011d968c(reinterpret_cast<UnkGuiDisplayObject*>(self), self->label);
    if (self->value)
        fn_71011ec424(self->label, CRntString("true"));
    else
        fn_71011ec424(self->label, CRntString("false"));
    fn_71011cd5a0(self->label);
    fn_71011ed018(static_cast<UnkGuiLabel*>(fn_71011c08dc(reinterpret_cast<UnkMissionLogButton_ovb0079*>(self))), 0);
    if (self->on_change.data != &g_string_pool->empty)
        fn_7100000790(self->on_change.Text(), "b", self->value);
}

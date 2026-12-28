// Unit 2545: fn_7100dd8490 resets a counter, hides the label at +0x178, sets its text to one of two
// global texts (picked by the flag at +0xbd) and shows it again.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/CEvent.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "types.h"

extern const char32_t* g_unk_7101aa9700;
extern const char32_t* g_unk_7101aa9708;

struct UnkLabelOwner_ldd8490 {
    u8 pad_0x0[0xb0];
    u32 field_0xb0;
    u8 pad_0xb4[0x9];
    bool field_0xbd;
    u8 pad_0xbe[0xba];
    UnkGuiDisplayObject* label;  // 0x178
};
static_assert(__builtin_offsetof(UnkLabelOwner_ldd8490, label) == 0x178, "UnkLabelOwner_ldd8490 layout");

void fn_7100dd8490(UnkLabelOwner_ldd8490* self) {
    self->field_0xb0 = 0;
    fn_71011cdce8(self->label, false);
    fn_71011cdc30(self->label, false);
    bool alternate = self->field_0xbd;
    UnkGuiDisplayObject* label = self->label;
    if (alternate) {
        UnkGuiText text;
        fn_7100066a50(&text, g_unk_7101aa9708);
        fn_71011ec468(static_cast<UnkGuiLabel*>(label), text, false);
        fn_7100066e44(&text);
    } else {
        UnkGuiText text;
        fn_7100066a50(&text, g_unk_7101aa9700);
        fn_71011ec468(static_cast<UnkGuiLabel*>(label), text, false);
        fn_7100066e44(&text);
    }
    fn_71011cdce8(self->label, true);
    fn_71011cdc30(self->label, true);
}

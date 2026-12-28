// Unit 1689 (GUI::CMapMenuController area): steps a show/hide transition and, when shown, fades in
// a caption object and a text label, then drives the transition toward the new state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntString.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2747.h"

struct UnkGuiObjectRef {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* object;
};

struct UnkMapMenuMode {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkMapMenuPanel {
    u8 pad_0x0[0x250];
    UnkGuiObjectRef* caption_ref;  // +0x250
    UnkGuiObjectRef* label_ref;    // +0x258
    u8 pad_0x260[0x4d0 - 0x260];
    base::global::CRntString text;  // +0x4d0
    u8 pad_after_text[0x618 - 0x4d0 - sizeof(base::global::CRntString)];
    u8 transition[0x6e8 - 0x618];  // +0x618
    f32 alpha;                     // +0x6e8
    u8 pad_0x6ec[4];
    s32 mode;                      // +0x6f0
    u8 pad_0x6f4[0x928 - 0x6f4];
    UnkMapMenuMode* map_mode;      // +0x928

    UnkGuiDisplayObject* Caption() const { return caption_ref ? caption_ref->object : nullptr; }
    UnkGuiDisplayObject* Label() const { return label_ref ? label_ref->object : nullptr; }
};
static_assert(__builtin_offsetof(UnkMapMenuPanel, text) == 0x4d0, "text");
static_assert(__builtin_offsetof(UnkMapMenuPanel, transition) == 0x618, "transition");
static_assert(__builtin_offsetof(UnkMapMenuPanel, map_mode) == 0x928, "map_mode");

void fn_7100b40434(UnkMapMenuPanel* self, bool instant, f32 dt) {
    fn_7100eb7470(self->transition, dt);
    UnkGuiDisplayObject* caption = self->Caption();
    if (caption == nullptr)
        return;

    bool has_text = self->text.data != nullptr && self->text.data[0] != '\0';
    bool show = has_text &&
                ((self->map_mode != nullptr && self->map_mode->state == 1) || self->mode == 1);
    fn_71011cfba8(caption, self->alpha);
    if (show) {
        fn_71011cdc30(self->Caption(), true);
        if (self->Label() != nullptr) {
            fn_71011ec424(self->Label(), self->text);
            fn_71011cec68(self->Label(), self->alpha);
            fn_71011cdc30(self->Label(), true);
        }
    }
    fn_7100eb7358(self->transition, show, instant);
}

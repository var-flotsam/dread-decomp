// Two flag setters of a GUI display object (game/UnkGuiDisplayObject.h). fn_71011cdce8 sets the object's own
// Enabled (+0xb4): marks the derived flags stale and, when the object is under the root's object and its
// derived enabled flag (+0x74) changed, sends the event Enabled or Disabled (kinds 0 and 1). fn_71011cf2a4
// sets Focusable (+0x181): when the object is enabled under the root's object and the flag changed, adds the
// object to the GUI root's focusable objects or takes it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "types.h"

// Whether the object is enabled, with every parent, under the root's object.
static inline u8 IsEnabled_71011cdce8(UnkGuiDisplayObject* self) {
    if (!self->field_0x74)
        return 0;
    if (self->field_0x183)
        fn_71011cee40(self);
    return self->field_0x76;
}

static inline void Notify_71011cdce8(UnkGuiDisplayObject* self, s32 kind) {
    UnkGuiEvent ev;
    fn_710120235c(&ev, self, &kind, nullptr);
    fn_71011b6e0c(g_unk_717271e8f8, &ev);
    fn_7101202488(&ev);
}

void fn_71011cdce8(UnkGuiDisplayObject* self, bool value) {
    if (value == self->field_0xb4)
        return;
    if (self->field_0x183)
        fn_71011cee40(self);
    u8 before = IsEnabled_71011cdce8(self);
    self->field_0xb4 = value;
    if (!self->field_0x184) {
        self->field_0x184 = true;
        self->vf_0xa0();
    }
    self->field_0x183 = true;
    self->field_0x144 |= 0x40;
    fn_71011cee40(self);
    bool after = IsEnabled_71011cdce8(self) != 0;
    if (before == after)
        return;
    if (after)
        Notify_71011cdce8(self, 0);
    else
        Notify_71011cdce8(self, 1);
}

// Focusable as the root sees it: only while the object is enabled under the root's object.
static inline bool IsFocusable_71011cf2a4(UnkGuiDisplayObject* self) {
    return self->field_0x76 && self->field_0x74 && self->field_0x181;
}

void fn_71011cf2a4(UnkGuiDisplayObject* self, bool value) {
    if (self->field_0x181 == value)
        return;
    if (self->field_0x183)
        fn_71011cee40(self);
    // The old state is the flag's byte as stored, not a bool made from it: the original compares
    // that byte with the new state.
    u8 before = self->field_0x76 && self->field_0x74 ? self->field_0x181 : 0;
    self->field_0x181 = value;
    bool after = IsFocusable_71011cf2a4(self);
    if (before == after)
        return;
    if (after)
        fn_71011b7514(g_unk_717271e8f8, self);
    else
        fn_71011b5d94(g_unk_717271e8f8, self);
}

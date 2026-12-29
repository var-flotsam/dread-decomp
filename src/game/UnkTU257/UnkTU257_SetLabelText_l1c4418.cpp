// UnkTU257: sets a label node's text and counts its visible characters; a control character 1 to 9
// and colour tags "{c<digit>}" are not counted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU257.h"
#include "game/UnkTextNode257.h"
#include "types.h"

// Whether a colour tag "{c<digit>}" (or "{C<digit>}") starts at `i`.
static inline bool IsColorTag(const base::WideString& text, u32 i) {
    if (i + 4 > text.length)
        return false;
    const char32_t* s = text.characters;
    return s[i] == U'{' && s[i + 3] == U'}' && s[i + 2] >= U'0' && s[i + 2] <= U'9' &&
           (s[i + 1] == U'c' || s[i + 1] == U'C');
}

void fn_71001c4418(void* p, const s32* string) {
    UnkTextNode257* self = static_cast<UnkTextNode257*>(p);
    const char32_t* characters = reinterpret_cast<const char32_t*>(string);
    fn_7100066af0(reinterpret_cast<UnkLayoutText*>(&self->text), characters);
    self->text_changed = true;
    self->visible_count = 0;
    const u32 length = self->text.characters ? self->text.length : 0;
    u32 control = 0;  // the control character skipped last, until a character is counted
    for (u32 i = 0; i < length; ++i) {
        const char32_t c = characters[i];
        if (control == 0 && c >= 1 && c <= 9) {
            control = c;
            continue;
        }
        if (IsColorTag(self->text, i)) {
            i += 3;
            continue;
        }
        control = 0;
        ++self->visible_count;
    }
}

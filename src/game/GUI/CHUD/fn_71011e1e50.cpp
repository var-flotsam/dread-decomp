// GUI::CHUD (unit 2751): tints every child of the HUD white or clear (by `shown`; the child with name
// hash 0x6b2c8fa02cae947e by `highlight`, or not at all when `keep` is set) over a quarter second, and
// keeps `shown` at +0x234.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/GUI/UnkListLink_l200790.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkColor_1e50 {
    f32 r, g, b, a;
    UnkColor_1e50(f32 r, f32 g, f32 b, f32 a) : r(r), g(g), b(b), a(a) {}
};

// A display object as far as its name id (+0x130).
struct UnkNamedObject_1e50 {
    u8 pad_0x0[0x130];
    StringPoolEntry* name;  // 0x130
};

struct UnkHud_1e50 {
    u8 pad_0x0[0x1d0];
    UnkListLink_l200790* children;  // 0x1d0
    u8 pad_0x1d8[0x5c];
    bool shown;  // 0x234
};
static_assert(__builtin_offsetof(UnkHud_1e50, shown) == 0x234, "UnkHud_1e50 layout");

static inline u64 NameHash(UnkGuiDisplayObject* object) {
    return reinterpret_cast<UnkNamedObject_1e50*>(object)->name->Key();
}

static inline const unk_gui::UnkColor* AsColor(const UnkColor_1e50& color) {
    return reinterpret_cast<const unk_gui::UnkColor*>(&color);
}

static inline void SetTint(UnkListLink_l200790* link, f32 level) {
    fn_71011ce488(link->item, AsColor(UnkColor_1e50(level, level, level, level)));
    fn_71011ce208(link->item, 0.25f);
}

static inline void Tint(UnkListLink_l200790* link, bool lit) {
    if (lit)
        SetTint(link, 1.0f);
    else
        SetTint(link, 0.0f);
}

void fn_71011e1e50(UnkHud_1e50* self, bool shown, bool keep, bool highlight) {
    for (UnkListLink_l200790* link = self->children; link; link = link->next) {
        if (NameHash(link->item) != 0x6b2c8fa02cae947e)
            Tint(link, shown);
        else if (!keep)
            Tint(link, highlight);
    }
    self->shown = shown;
}

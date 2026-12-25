// GUI::CPopUpGeneric unit. fn_7100b61748: shows the pop-up once: sets up the game's mode holder if
// needed, focuses the given object, and fills the three labels from string ids (hidden when empty).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkGuiFocusUser238;

void fn_7100b619b4(UnkGuiFocusUser238* self);
char* fn_7100b61670(char* p0);

struct UnkModeHolder_lb61748 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual bool vf_0x68();  // whether it is set up
    virtual void vf_0x70();  // sets it up
};

struct UnkPopUpGeneric_lb61748 {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    bool field_0x230;
    u8 pad_0x231[0x240 - 0x231];
    WeakHandle* focus;  // 0x240
    u8 pad_0x248[0x8];
    UnkGuiDisplayObject* container;  // 0x250
    u8 pad_0x258[0x8];
    UnkGuiDisplayObject* label_0x260;
    UnkGuiDisplayObject* label_0x268;
    UnkGuiDisplayObject* label_0x270;
    u8 pad_0x278[0x3d8 - 0x278];
    bool shown;  // 0x3d8

    void vf_0x78(s32 a, bool b) { reinterpret_cast<void (*)(UnkPopUpGeneric_lb61748*, s32, bool)>(vtable[0x78 / 8])(this, a, b); }
};

static_assert(__builtin_offsetof(UnkPopUpGeneric_lb61748, label_0x260) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkPopUpGeneric_lb61748, shown) == 0x3d8, "layout");

inline bool IsEmpty(const base::global::CStrId& text) { return text.data == &g_string_pool->empty; }

bool fn_7100b61748(UnkPopUpGeneric_lb61748* self, UnkWeakTarget* focus, const base::global::CStrId* text0,
                   const base::global::CStrId* text1, const base::global::CStrId* text2) {
    if (self->shown)
        return false;
    self->shown = true;

    UnkModeHolder_lb61748* holder = static_cast<UnkModeHolder_lb61748*>(g_unk_7101d47310->field_0x498);
    if (!holder->vf_0x68()) {
        self->field_0x230 = true;
        holder->vf_0x70();
    }
    UnkGuiDisplayObject* object = reinterpret_cast<UnkGuiDisplayObject*>(self);
    fn_71011cdc30(object, true);
    fn_71011cdce8(object, true);

    if (focus) {
        WeakHandle* handle = GetWeakHandle(focus);
        AssignRef(&self->focus, handle);
        fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(handle ? handle->target : nullptr), true);
        fn_71011d968c(self->container, reinterpret_cast<UnkGuiDisplayObject*>(focus));
    }

    self->vf_0x78(-2000, true);
    fn_7100b619b4(reinterpret_cast<UnkGuiFocusUser238*>(self));
    fn_7100b61670(reinterpret_cast<char*>(self));
    fn_71011cdce8(self->label_0x260, !IsEmpty(*text0));
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(self->label_0x260), reinterpret_cast<const char32_t*>(text0));
    fn_71011cdce8(self->label_0x268, !IsEmpty(*text1));
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(self->label_0x268), reinterpret_cast<const char32_t*>(text1));
    fn_71011cdce8(self->label_0x270, !IsEmpty(*text2));
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(self->label_0x270), reinterpret_cast<const char32_t*>(text2));
    fn_71011cd5a0(object);
    return true;
}

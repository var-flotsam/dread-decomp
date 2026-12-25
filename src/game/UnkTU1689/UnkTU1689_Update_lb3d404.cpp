// GUI::CMapMenuController's unit (1689): a per-frame update. Steps the menu unless the root's timer says
// otherwise, then shows or hides each listed display object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkMapMenu_lb3d404 {
    u8 pad_0x0[0x231];
    bool field_0x231;
    u8 pad_0x232[0x270 - 0x232];
    base::UnkCountedArray<UnkGuiHandleObj*, 8> items;  // 0x270
    u8 pad_0x2b4[0x8c0 - 0x2b4];
    u32 field_0x8c0;
};
static_assert(__builtin_offsetof(UnkMapMenu_lb3d404, items) == 0x270, "");
static_assert(__builtin_offsetof(UnkMapMenu_lb3d404, field_0x8c0) == 0x8c0, "");

// A counted reference held for the length of a scope.
struct HeldHandle_lb3d404 {
    UnkGuiHandleObj* ptr;

    explicit HeldHandle_lb3d404(UnkGuiHandleObj* p) : ptr(nullptr) {
        if (p) {
            ptr = p;
            ++p->ref_count;
        }
    }
    ~HeldHandle_lb3d404() {
        if (UnkGuiHandleObj* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkGuiDisplayObjectContainer* Get() const { return ptr ? ptr->target : nullptr; }
};

struct UnkMapMenu_lb3d508;
void fn_7100b3d508(UnkMapMenu_lb3d508* self);
void fn_7100b3d6b8(UnkMapMenu_lb3d404* self, f32 dt);

void fn_7100b3d404(UnkMapMenu_lb3d404* self, f32 dt) {
    fn_7100b3d508(reinterpret_cast<UnkMapMenu_lb3d508*>(self));
    if (!fn_710002fb70(&g_unk_717271e8f8->field_0xca8))
        fn_7100b3d6b8(self, dt);
    for (UnkGuiHandleObj **it = self->items.begin(), **end = self->items.end(); it != end; ++it) {
        HeldHandle_lb3d404 handle(*it);
        UnkGuiDisplayObject* object = handle.Get();
        if (self->field_0x231)
            fn_71011cdc30(object, false);
        else
            fn_71011cdc30(object, self->field_0x8c0 == 0);
    }
}

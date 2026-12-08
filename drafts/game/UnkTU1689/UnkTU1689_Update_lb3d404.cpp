// GUI::CMapMenuController's unit (1689): a per-frame update. Picks the centred id (fn_7100b3d508),
// steps the menu unless the root's key list says otherwise, then shows or hides each listed
// display object. Names and layouts are placeholders.
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkMapMenu_lb3d404 {
    u8 pad_0x0[0x231];
    bool field_0x231;
    u8 pad_0x232[0x270 - 0x232];
    u32 count;                    // 0x270
    UnkGuiHandleObj* items[8];    // 0x274
    u8 pad_0x2b4[0x8c0 - 0x2b4];
    u32 field_0x8c0;
} __attribute__((packed));
static_assert(__builtin_offsetof(UnkMapMenu_lb3d404, items) == 0x274, "");
static_assert(__builtin_offsetof(UnkMapMenu_lb3d404, field_0x8c0) == 0x8c0, "");

// A counted reference held for the length of a scope.
struct HeldHandle {
    UnkGuiHandleObj* ptr;

    explicit HeldHandle(UnkGuiHandleObj* p) : ptr(p) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~HeldHandle() {
        if (UnkGuiHandleObj* p = ptr) {
            --p->ref_count;
            if (p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkGuiDisplayObject* Get() const { return ptr ? ptr->target : nullptr; }
};

void fn_7100b3d508(UnkMapMenu_lb3d404* self);
void fn_7100b3d6b8(UnkMapMenu_lb3d404* self, f32 dt);

void fn_7100b3d404(UnkMapMenu_lb3d404* self, f32 dt) {
    fn_7100b3d508(self);
    if (!fn_710002fb70(&g_unk_717271e8f8->field_0xca8))
        fn_7100b3d6b8(self, dt);
    for (UnkGuiHandleObj **it = self->items, **end = self->items + self->count; it != end; ++it) {
        HeldHandle handle(*it);
        fn_71011cdc30(handle.Get(), self->field_0x231 ? false : self->field_0x8c0 == 0);
    }
}

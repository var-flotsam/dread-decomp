// UnkTU2744 (gui/scripts/guimanager.lua). fn_71011b7c28: starts dragging a GUI object: ends the drag
// in progress (event 0x1f), keeps a weak reference to the new object, sends it event 0x1e and keeps the
// offset from the grab point to the object's anchor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2755.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The drag state of the GUI root (the members after its focus handles).
struct UnkGuiRootDrag {
    u8 pad_0x0[0x242];
    bool dragging;       // 0x242
    u8 pad_0x243;
    f32 offset_x;        // 0x244
    f32 offset_y;        // 0x248
    u8 pad_0x24c[0x14];
    WeakHandle* dragged;  // 0x260
};
static_assert(__builtin_offsetof(UnkGuiRootDrag, dragged) == 0x260, "UnkGuiRootDrag placeholder layout");

// The top-left corner of `object` when its centre is at `pos`, in its parent's space.
inline void GrabCorner(UnkGuiDisplayObject* object, const UnkLabelVec2* pos, f32& x, f32& y) {
    UnkGuiObjectState* state = fn_71011cde14(object);
    f32 half_w = state->field_0x1c.x * 0.5f;
    f32 half_h = state->field_0x1c.y * 0.5f;
    UnkVec2Result corner(pos->x - half_w, pos->y - half_h);
    x = corner.x;
    y = corner.y;
    if (object->field_0x120) {
        UnkVec2Result local = fn_71011cf12c(object->field_0x120, corner);
        x = local.x;
        y = local.y;
    }
}

void fn_71011b7c28(UnkGuiRoot* root, const UnkLabelVec2* size, UnkGuiDisplayObject* object) {
    UnkGuiRootDrag* drag = reinterpret_cast<UnkGuiRootDrag*>(root);
    UnkGuiEvent event;
    if (drag->dragging) {
        WeakHandle* handle = drag->dragged;
        if (handle && handle->target) {
            {
                s32 kind = 0x1f;
                fn_710120235c(&event, reinterpret_cast<UnkGuiDisplayObject*>(handle->target), &kind, nullptr);
            }
            fn_71011b6e0c(root, &event);
            WeakHandle* current = drag->dragged;
            if (current && current->target)
                ResetRef(&drag->dragged);
            fn_7101202488(&event);
        }
        drag->dragging = false;
    }

    AssignRef(&drag->dragged, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(object)));

    {
        s32 kind = 0x1e;
        fn_710120235c(&event, object, &kind, nullptr);
    }
    fn_71011b6e0c(root, &event);

    UnkGuiDisplayObject* target =
        drag->dragged ? reinterpret_cast<UnkGuiDisplayObject*>(drag->dragged->target) : nullptr;
    drag->dragging = target != nullptr;
    UnkGuiPos anchor = fn_71011f6240(&target->field_0x78, 0, 0);
    f32 x, y;
    GrabCorner(target, size, x, y);
    f32 ax = anchor.x;
    f32 ay = anchor.y;
    drag->offset_x = ax - x;
    drag->offset_y = ay - y;
    fn_7101202488(&event);
}

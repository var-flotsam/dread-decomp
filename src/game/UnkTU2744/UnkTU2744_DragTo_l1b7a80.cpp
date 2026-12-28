// UnkTU2744 (gui/scripts/guimanager.lua). fn_71011b7a80: moves the dragged GUI object to a point and
// sends it the drag event (0x20) with the new position; if nothing can be dragged, ends the drag (0x1f).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "game/PropertyBag.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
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

// The dragged object's further virtual functions.
struct UnkGuiDraggable : UnkGuiDisplayObject {
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0(const UnkVec2Result* position);  // moves the object
};

// The property keys of the drag event's position (x, y).
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_7172a0d0f8[2];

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

inline UnkGuiDisplayObject* Target(const WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr;
}

void fn_71011b7a80(UnkGuiRoot* root, const UnkLabelVec2* point) {
    UnkGuiRootDrag* drag = reinterpret_cast<UnkGuiRootDrag*>(root);
    WeakHandle* handle = drag->dragged;
    UnkGuiDisplayObject* object = Target(handle);
    // +0x182: the object is being dragged.
    if (!object || !object->pad_0x182) {
        if (!drag->dragging)
            return;
        if (handle && handle->target) {
            UnkGuiEvent event;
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
        return;
    }

    const bool has_parent = object->field_0x120 != nullptr;
    UnkVec2Result position(0.0f, 0.0f);
    if (has_parent) {
        f32 x, y;
        GrabCorner(object, point, x, y);
        position = UnkVec2Result(x + drag->offset_x, y + drag->offset_y);
        reinterpret_cast<UnkGuiDraggable*>(drag->dragged->target)->vf_0xc0(&position);
    }
    UnkGuiEvent event;
    {
        UnkGuiDisplayObject* target = Target(drag->dragged);
        s32 kind = 0x20;
        fn_710120235c(&event, target, &kind, nullptr);
    }
    fn_710033187c(fn_71012024f4(&event), g_unk_7172a0d0f8[0], position.x);
    fn_710033187c(fn_71012024f4(&event), g_unk_7172a0d0f8[1], position.y);
    fn_71011b6e0c(root, &event);
    fn_7101202488(&event);
}

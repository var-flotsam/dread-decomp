// Unit 2744 (gui/scripts/guimanager.lua): moves the GUI root's dragged object to a point and sends
// the drag event (kind 0x20) with the new position; when nothing is dragged, ends the drag (kind 0x1f).
// Names and layouts are placeholders.

#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "game/PropertyBag.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The dragged object, seen through the root's weak handle.
struct UnkDragObject_b7a80 {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18(); virtual void vf_0x20();
    virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38(); virtual void vf_0x40(); virtual void vf_0x48();
    virtual void vf_0x50(); virtual void vf_0x58(); virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70();
    virtual void vf_0x78(); virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8();
    virtual void vf_0xc0(const UnkVec2Result* position);  // moves the object

    u8 pad_0x8[0x118];
    UnkGuiDisplayObject* field_0x120;  // the parent
    u8 pad_0x128[0x5a];
    bool field_0x182;  // the object is being dragged
};
static_assert(__builtin_offsetof(UnkDragObject_b7a80, field_0x120) == 0x120, "UnkDragObject_b7a80 layout");
static_assert(__builtin_offsetof(UnkDragObject_b7a80, field_0x182) == 0x182, "UnkDragObject_b7a80 layout");

// The GUI root's drag state.
struct UnkGuiRootDrag_b7a80 {
    u8 pad_0x0[0x242];
    bool field_0x242;    // a drag is under way
    u8 pad_0x243;
    f32 field_0x244;     // the offset added to the position (x)
    f32 field_0x248;     // (y)
    u8 pad_0x24c[0x14];
    WeakHandle* field_0x260;  // the dragged object
};
static_assert(__builtin_offsetof(UnkGuiRootDrag_b7a80, field_0x244) == 0x244, "UnkGuiRootDrag_b7a80 layout");
static_assert(__builtin_offsetof(UnkGuiRootDrag_b7a80, field_0x260) == 0x260, "UnkGuiRootDrag_b7a80 layout");

// The property keys of the drag event's position (x, y).
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_7172a0d0f8[2];

static inline UnkDragObject_b7a80* DragObject(WeakHandle* handle) {
    return reinterpret_cast<UnkDragObject_b7a80*>(handle->target);
}

void fn_71011b7a80(UnkGuiRootDrag_b7a80* self, const UnkVec2Result& point) {
    WeakHandle* handle = self->field_0x260;
    UnkDragObject_b7a80* object;
    if (handle && (object = DragObject(handle)) && object->field_0x182) {
        UnkVec2Result position(0.0f, 0.0f);
        if (object->field_0x120) {
            UnkGuiObjectState* state = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(object));
            UnkVec2Result local(point.x - state->field_0x1c.x * 0.5f, point.y - state->field_0x1c.y * 0.5f);
            f32 x = local.x;
            f32 y = local.y;
            if (object->field_0x120) {
                UnkVec2Result moved = fn_71011cf12c(object->field_0x120, local);
                x = moved.x;
                y = moved.y;
            }
            position.x = x + self->field_0x244;
            position.y = y + self->field_0x248;
            DragObject(self->field_0x260)->vf_0xc0(&position);
        }
        WeakHandle* current = self->field_0x260;
        UnkGuiEvent event;
        s32 kind = 0x20;
        fn_710120235c(&event, current ? reinterpret_cast<UnkGuiDisplayObject*>(current->target) : nullptr, &kind,
                      nullptr);
        fn_710033187c(fn_71012024f4(&event), g_unk_7172a0d0f8[0], position.x);
        fn_710033187c(fn_71012024f4(&event), g_unk_7172a0d0f8[1], position.y);
        fn_71011b6e0c(reinterpret_cast<UnkGuiRoot*>(self), &event);
        fn_7101202488(&event);
        return;
    }
    if (!self->field_0x242)
        return;
    if (handle && handle->target) {
        UnkGuiEvent event;
        s32 kind = 0x1f;
        fn_710120235c(&event, reinterpret_cast<UnkGuiDisplayObject*>(handle->target), &kind, nullptr);
        fn_71011b6e0c(reinterpret_cast<UnkGuiRoot*>(self), &event);
        WeakHandle* current = self->field_0x260;
        if (current && current->target)
            ResetRef(&self->field_0x260);
        fn_7101202488(&event);
    }
    self->field_0x242 = false;
}

// Unit 2744 (gui/scripts/guimanager.lua): moves the GUI root's focus to the next object of its focus ring
// that can take it, after the focused one and wrapping round to the head.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkGuiManager_71011b3840;
bool fn_71011cffe4(UnkGuiDisplayObject* object, UnkGuiDisplayObject* container);

// A node of the focus ring: the weak handle of an object and the next node.
struct UnkGuiFocusNode_l1b5050 {
    WeakHandle* handle;
    UnkGuiFocusNode_l1b5050* next;
};

// The root as this function reads it: the focus ring, the focused object and the scope it stays in.
struct UnkGuiRootFocus_l1b5050 {
    u8 pad_0x0[0x1c0];
    u32 count;                      // 0x1c0
    UnkGuiFocusNode_l1b5050* head;  // 0x1c8
    u8 pad_0x1d0[0x60];
    WeakHandle* focus;  // 0x230
    WeakHandle* scope;  // 0x238
};
static_assert(__builtin_offsetof(UnkGuiRootFocus_l1b5050, scope) == 0x238, "UnkGuiRootFocus_l1b5050 layout");

// A display object's value at +0x138: negative keeps it out of the ring.
struct UnkGuiFocusable_l1b5050 {
    u8 pad_0x0[0x138];
    s32 field_0x138;
};

static inline UnkGuiDisplayObject* TargetOf(WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr;
}

static inline bool CanFocus(UnkGuiRootFocus_l1b5050* root, UnkGuiFocusNode_l1b5050* node) {
    UnkGuiDisplayObject* object = TargetOf(node->handle);
    if (!object)
        return false;
    if (!fn_71011cde14(object)->field_0x3e || !object->field_0x181)
        return false;
    UnkGuiDisplayObject* scope = TargetOf(root->scope);
    if (scope && scope != object) {
        UnkGuiDisplayObject* container = fn_710009d50c(scope->GetClass(), fn_71011d7b84()) ? scope : nullptr;
        if (!fn_71011cffe4(object, container))
            return false;
    }
    return reinterpret_cast<UnkGuiFocusable_l1b5050*>(node->handle->target)->field_0x138 >= 0;
}

void fn_71011b5050(UnkGuiManager_71011b3840* self) {
    auto* root = reinterpret_cast<UnkGuiRootFocus_l1b5050*>(self);
    if (!root->count)
        return;
    UnkGuiDisplayObject* target = nullptr;
    UnkGuiFocusNode_l1b5050* it;
    UnkGuiFocusNode_l1b5050* found = nullptr;
    if (root->focus && root->focus->target) {
        UnkGuiDisplayObject* focused = reinterpret_cast<UnkGuiDisplayObject*>(root->focus->target);
        found = root->head;
        if (found) {
            do {
                if (TargetOf(found->handle) == focused)
                    break;
                found = found->next;
            } while (found);
        }
        it = found->next;
        if (!it)
            it = root->head;
    } else {
        it = root->head;
    }
    do {
        if (CanFocus(root, it)) {
            target = TargetOf(it->handle);
        } else {
            // Wraps round to the head, unless the walk is back where it started.
            it = it->next;
            if (it == found)
                continue;
            if (!it)
                it = root->head;
        }
    } while (!target && it != found);
    if (target)
        fn_71011b6bbc(reinterpret_cast<UnkGuiRoot*>(root), target, false);
}

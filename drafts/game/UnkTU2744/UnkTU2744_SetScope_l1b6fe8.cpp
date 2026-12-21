// UnkTU2744 (gui/scripts/guimanager.lua): makes an object the GUI root's scope (+0x238); the modal and
// focus references that no longer fit inside it are sent a lost event and dropped. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiRoot.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkGuiManager_71011b3840;
void fn_71011b5050(UnkGuiManager_71011b3840* self);
bool fn_71011cffe4(UnkGuiDisplayObject* object, UnkGuiDisplayObject* container);

struct UnkGuiRootScope_l1b6fe8 {
    u8 pad_0x0[0x230];
    WeakHandle* focus;  // 0x230
    WeakHandle* scope;  // 0x238
    u8 pad_0x240[0x20];
    WeakHandle* modal;  // 0x260
    u8 pad_0x268[8];
    bool field_0x270;
};

static inline UnkGuiDisplayObject* TargetOf(WeakHandle* h) {
    return reinterpret_cast<UnkGuiDisplayObject*>(h->target);
}

// Whether `object` can stay as it is: it is shown and takes the focus, and it lies inside the scope
// (or there is no scope to leave).
static inline bool StaysInScope(UnkGuiRootScope_l1b6fe8* root, UnkGuiDisplayObject* object) {
    if (!fn_71011cde14(object)->field_0x3e || !object->field_0x181)
        return false;
    WeakHandle* scope = root->scope;
    if (!scope)
        return true;
    UnkGuiDisplayObject* container = TargetOf(scope);
    if (!container || container == object)
        return true;
    if (!fn_710009d50c(container->GetClass(), fn_71011d7b84()))
        container = nullptr;
    return fn_71011cffe4(object, container);
}

static inline void SendLost(UnkGuiRootScope_l1b6fe8* root, UnkGuiDisplayObject* object, s32 kind) {
    UnkGuiEvent ev;
    fn_710120235c(&ev, object, &kind, nullptr);
    fn_71011b6e0c(reinterpret_cast<UnkGuiRoot*>(root), &ev);
    fn_7101202488(&ev);
}

void fn_71011b6fe8(UnkGuiRootScope_l1b6fe8* root, UnkGuiDisplayObject* object) {
    WeakHandle* cur = root->scope;
    UnkGuiDisplayObject* current = cur ? TargetOf(cur) : nullptr;
    if (current == object)
        return;
    WeakHandle* handle = object ? GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(object)) : nullptr;
    AssignRef(&root->scope, handle);
    if (!handle || !handle->target) {
        fn_71011b5050(reinterpret_cast<UnkGuiManager_71011b3840*>(root));
        return;
    }
    if (root->modal && root->modal->target) {
        WeakHandle* focus = root->focus;
        UnkGuiDisplayObject* f = focus ? TargetOf(focus) : nullptr;
        if (!(f && StaysInScope(root, f))) {
            if (root->modal && TargetOf(root->modal)) {
                SendLost(root, TargetOf(root->modal), 0x1a);
                ResetRef(&root->modal);
            }
            root->field_0x270 = false;
        }
    }
    WeakHandle* focus = root->focus;
    UnkGuiDisplayObject* f = focus ? TargetOf(focus) : nullptr;
    if (!f)
        return;
    if (StaysInScope(root, f))
        return;
    if (root->focus && TargetOf(root->focus)) {
        SendLost(root, TargetOf(root->focus), 3);
        ResetRef(&root->focus);
    }
    fn_71011b5050(reinterpret_cast<UnkGuiManager_71011b3840*>(root));
}

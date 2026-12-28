// UnkTU2744 (gui/scripts/guimanager.lua): makes an object the GUI root's scope (+0x238); the modal and
// focus references that no longer fit inside it are sent a lost event and dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    UnkRefObject* scope;  // 0x238: a weak handle
    u8 pad_0x240[0x20];
    WeakHandle* modal;  // 0x260
    u8 pad_0x268[8];
    bool field_0x270;
};

// The object a weak handle refers to, or null.
static inline UnkGuiDisplayObject* TargetOf(UnkRefObject* ref) {
    WeakHandle* handle = static_cast<WeakHandle*>(ref);
    return handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr;
}

// Whether `object` can stay as it is: it is shown and takes the focus, and it lies inside the scope
// (or there is no scope to leave).
static inline bool StaysInScope(UnkGuiRootScope_l1b6fe8* root, UnkGuiDisplayObject* object) {
    if (!fn_71011cde14(object)->field_0x3e || !object->field_0x181)
        return false;
    UnkGuiDisplayObject* container = TargetOf(root->scope);
    if (!container || container == object)
        return true;
    if (!fn_710009d50c(container->GetClass(), fn_71011d7b84()))
        container = nullptr;
    return fn_71011cffe4(object, container);
}

// Sends the object the event of the given kind.
static inline void SendEvent(UnkGuiRootScope_l1b6fe8* root, UnkGuiDisplayObject* object, s32 kind) {
    UnkGuiEvent event;
    s32 event_kind = kind;
    fn_710120235c(&event, object, &event_kind, nullptr);
    fn_71011b6e0c(reinterpret_cast<UnkGuiRoot*>(root), &event);
    fn_7101202488(&event);
}

void fn_71011b6fe8(UnkGuiRootScope_l1b6fe8* root, UnkGuiDisplayObject* object) {
    if (TargetOf(root->scope) == object)
        return;
    UnkRefObject* handle =
        object ? static_cast<UnkRefObject*>(GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(object))) : nullptr;
    AssignRef(&root->scope, handle);
    if (!TargetOf(handle)) {
        fn_71011b5050(reinterpret_cast<UnkGuiManager_71011b3840*>(root));
        return;
    }
    if (TargetOf(root->modal)) {
        UnkGuiDisplayObject* focused = TargetOf(root->focus);
        if (!focused || !StaysInScope(root, focused)) {
            if (UnkGuiDisplayObject* modal = TargetOf(root->modal)) {
                SendEvent(root, modal, 0x1a);
                ResetRef(&root->modal);
            }
            root->field_0x270 = false;
        }
    }
    UnkGuiDisplayObject* focused = TargetOf(root->focus);
    if (!focused || StaysInScope(root, focused))
        return;
    if (UnkGuiDisplayObject* lost = TargetOf(root->focus)) {
        SendEvent(root, lost, 3);
        ResetRef(&root->focus);
    }
    fn_71011b5050(reinterpret_cast<UnkGuiManager_71011b3840*>(root));
}

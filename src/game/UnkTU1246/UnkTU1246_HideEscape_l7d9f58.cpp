// Unit 1246 (CEvacuationCountDown's): finds the escape composition under the in-game menu, or loads and
// sets it up and adds it to the menu, keeps a weak reference to it at +0x80 and sends it "OnHide".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The kept composition: the registry's handle, which is also the composition's weak handle.
struct UnkKeptComposition_l7d9f58 {
    UnkGuiHandle handle;

    WeakHandle** Slot() { return reinterpret_cast<WeakHandle**>(this); }
};

struct UnkEvacuationCountDown_l7d9f58 {
    u8 pad_0x0[0x80];
    UnkKeptComposition_l7d9f58 escape;  // 0x80
};

static inline UnkGuiDisplayObject* Target(WeakHandle* handle) {
    return reinterpret_cast<UnkGuiDisplayObject*>(handle->target);
}

// Makes `handle` refer to what `other` refers to, through that object's own weak handle.
static inline void Assign(UnkGuiHandle& handle, const UnkGuiHandle& other) {
    if (&handle != &other) {
        UnkWeakTarget* target = reinterpret_cast<UnkWeakTarget*>(other.Get());
        WeakHandle* weak = target ? GetWeakHandle(target) : nullptr;
        AssignRef(&handle.ptr, reinterpret_cast<UnkGuiHandleObj*>(weak));
    }
}

static inline void CallVf78(UnkGuiDisplayObject* object, s32 a, bool b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, bool)>(vtable[0x78 / 8])(object, a, b);
}

static inline void CallVf1e8(UnkGuiDisplayObject* object, const char* event, bool flag) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, const char*, bool)>(vtable[0x1e8 / 8])(object, event, flag);
}

static inline UnkGuiDisplayObjectContainer* Menu() {
    return reinterpret_cast<UnkGuiDisplayObjectContainer*>(fn_7100deac84(g_unk_7101d47310));
}

void fn_71007d9f58(UnkEvacuationCountDown_l7d9f58* self) {
    UnkGuiDisplayObject* found = fn_71011d94d4(Menu(), CStrId("escapecomposition", true));
    if (found) {
        UnkGuiDisplayObject* container = fn_710009d50c(found->GetClass(), fn_71011d7b84()) ? found : nullptr;
        AssignRef(self->escape.Slot(), GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(container)));
    } else {
        UnkGuiHandle& escape = self->escape.handle;
        if (!escape.Get()) {
            Assign(escape, fn_71011b69d8(g_unk_717271e8f8, CRntString("EscapeComposition")));
            if (!escape.Get())
                return;
            fn_71011cdce8(escape.Get(), true);
            fn_71011cf2a4(escape.Get(), false);
            fn_71011cf364(escape.Get(), -1);
            CallVf78(escape.ptr->target, 100, true);
            fn_71011cde44(escape.Get(), 2);
            fn_71011d968c(Menu(), escape.Get());
        }
    }
    CallVf1e8(Target(*self->escape.Slot()), "OnHide", false);
}

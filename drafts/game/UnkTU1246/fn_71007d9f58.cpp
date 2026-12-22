// Unit 1246 (CEvacuationCountDown's): finds the escape composition under the in-game menu, or loads and
// sets it up and adds it to the menu, keeps a weak reference to it at +0x80 and sends it "OnHide".
// Names and layouts are placeholders.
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

struct UnkEvacuationCountDown_l7d9f58 {
    u8 pad_0x0[0x80];
    WeakHandle* escape;  // 0x80
};

static inline UnkGuiDisplayObject* Target(WeakHandle* handle) {
    return reinterpret_cast<UnkGuiDisplayObject*>(handle->target);
}

// What `handle` refers to, or null.
static inline UnkGuiDisplayObject* Get(WeakHandle* handle) {
    return handle ? Target(handle) : nullptr;
}

// Makes `slot` refer to what the registry handle `other` refers to.
static inline void AssignFrom(WeakHandle** slot, const UnkGuiHandle& other) {
    if (reinterpret_cast<const void*>(slot) != &other)
        CopyWeakRef(slot, reinterpret_cast<WeakHandle*>(other.ptr));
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
        AssignRef(&self->escape, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(container)));
    } else {
        WeakHandle** slot = &self->escape;
        if (!Get(*slot)) {
            {
                CRntString name("EscapeComposition");
                UnkGuiHandle loaded = fn_71011b69d8(g_unk_717271e8f8, name);
                AssignFrom(slot, loaded);
            }
            UnkGuiDisplayObject* escape = Get(*slot);
            if (!escape)
                return;
            fn_71011cdce8(escape, true);
            fn_71011cf2a4(Get(*slot), false);
            fn_71011cf364(Get(*slot), -1);
            CallVf78(Target(*slot), 100, true);
            fn_71011cde44(Get(*slot), 2);
            fn_71011d968c(Menu(), Get(*slot));
        }
    }
    CallVf1e8(Target(self->escape), "OnHide", false);
}

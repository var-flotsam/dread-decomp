// Unit 2726 (gui/scripts/msemenu_ingame.lua): after the menus are opened, makes sure the skip-cinematic
// composition is held by the menu: it takes an existing one from the GUI root's menu container or loads it,
// sets it up and adds a loaded one to the container.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkReportRef.h"
#include "game/UnkTU2747.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;

struct UnkMenuOwner;
void fn_710118ae80(UnkMenuOwner* self);
UnkGuiDisplayObject* fn_71011d99ac(UnkGuiDisplayObject* container, u64 id);
UnkReportRef* fn_7101185c74(UnkReportRef* self, const UnkReportRef* other);

struct UnkMenuSkip_l18abf0 {
    u8 pad_0x0[0x100];
    WeakHandle* skip;  // 0x100
};

static inline UnkGuiDisplayObject* Target(WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr;
}

static inline void CallVf78(UnkGuiDisplayObject* object, s32 a, bool b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, bool)>(vtable[0x78 / 8])(object, a, b);
}

void fn_710118abf0(UnkMenuSkip_l18abf0* self) {
    fn_710118ae80(reinterpret_cast<UnkMenuOwner*>(self));
    if (self->skip && self->skip->target)
        return;

    UnkGuiRoot* root = g_unk_717271e8f8;
    UnkGuiDisplayObject* found =
        fn_71011d99ac(root->root_object, StringCrc64("SkipCinematicComposition", 0x18));
    if (found) {
        WeakHandle* handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(found));
        AssignRef(&self->skip, handle);
    } else {
        CRntString name("SkipCinematicComposition");
        UnkGuiHandle loaded = fn_71011b69d8(root, name);
        fn_7101185c74(reinterpret_cast<UnkReportRef*>(&self->skip), reinterpret_cast<const UnkReportRef*>(&loaded));
    }

    fn_71011cdce8(Target(self->skip), false);
    fn_71011cf2a4(Target(self->skip), false);
    fn_71011cf364(Target(self->skip), -1);
    CallVf78(self->skip->target ? Target(self->skip) : nullptr, -2000, true);
    fn_71011cde44(Target(self->skip), 2);
    if (!found)
        fn_71011d968c(root->root_object, Target(self->skip));
}

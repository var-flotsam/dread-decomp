// Unit 2727 (gui/scripts/msemenu_mainmenu.lua): loads the debug main menu composition and creates the
// main menu object, keeping weak handles to both, adding them to the GUI root's menu container and
// then starting the main menu in the state the arguments and the mode ask for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CName.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/CBossAIComponent.h"
#include "game/UnkModeFlags.h"
#include "game_s2/WeakHandle.h"
#include "../../game_s7/PropertyBagS7.h"
#include "types.h"

using base::global::CName;
using base::global::CRntString;
using base::global::CStrId;

struct UnkMenuItem_ovb0186;
struct UnkMainMenu_lb34488;
void fn_7100b34488(UnkMainMenu_lb34488* self);
void fn_7101192420(UnkGuiRoot* root, UnkMenuItem_ovb0186* item, const CStrId* id, PropertyBag* bag);
void fn_7100e02988(UnkGameManager* manager, UnkGuiDisplayObject* menu);

// Loads the composition `name` from the script `path` with the properties in `bag`.
UnkGuiHandle fn_71011b6030(UnkGuiRoot* root, const CRntString& name, const CRntString& path, PropertyBag* bag);
// The direct child of the container whose name's hash is `id`, or null.
UnkGuiDisplayObject* fn_71011d99ac(UnkGuiDisplayObject* container, u64 id);

// An object the debug menu's offset is set on (vtable slot 0xe).
struct UnkOffsetObject_l191cc0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void SetOffset(f32 value, s32 mode);
};

struct UnkChildNode_l191cc0 {
    UnkGuiDisplayObject* child;
    UnkChildNode_l191cc0* next;
};

struct UnkContainer_l191cc0 {
    u8 pad_0x0[0x1d0];
    UnkChildNode_l191cc0* children;
};

struct UnkChildNamed_l191cc0 {
    u8 pad_0x0[0x130];
    base::global::StringPoolEntry* name;
};

struct UnkMenuOwner_l191cc0 {
    u8 pad_0x0[0x50];
    UnkGuiDisplayObject* field_0x50;  // the main menu
    u8 pad_0x58[0x10];
    WeakHandle* field_0x68;           // handle of the debug menu
    WeakHandle* field_0x70;           // handle of the main menu
};
static_assert(__builtin_offsetof(UnkMenuOwner_l191cc0, field_0x70) == 0x70, "UnkMenuOwner_l191cc0 placeholder layout");

static inline UnkGuiDisplayObject* Target(WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkGuiDisplayObject*>(handle->target) : nullptr;
}

template <typename Getter>
static inline bool IsKindOf(UnkGuiDisplayObject* obj, Getter cls) {
    const base::reflection::CClass* actual = obj->GetClass();
    return fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(actual),
                         reinterpret_cast<const base::reflection::CType*>(cls()));
}

// The object if it is a GUI::CMainMenu, else null.
static inline base::reflection::ReflectedObject* AsMainMenu(UnkGuiDisplayObject* obj) {
    if (!obj || !IsKindOf(obj, fn_7100b34230))
        return nullptr;
    return reinterpret_cast<base::reflection::ReflectedObject*>(obj);
}

static inline bool HasName(UnkChildNamed_l191cc0* child, const CStrId& id) {
    return child->name == id.data;
}

// Hides the "Background" children of the debug menu's "Main" container.
static inline void HideBackgrounds(UnkGuiDisplayObject* menu) {
    UnkGuiDisplayObject* main = fn_71011d99ac(menu, CName("Main").hash);
    if (!main || !IsKindOf(main, fn_71011d7b84))
        return;
    for (UnkChildNode_l191cc0* node = reinterpret_cast<UnkContainer_l191cc0*>(main)->children; node; node = node->next) {
        UnkGuiDisplayObject* child = node->child;
        if (HasName(reinterpret_cast<UnkChildNamed_l191cc0*>(child), CStrId("Background", true)))
            fn_71011cdce8(child, false);
    }
}

static inline UnkWeakTarget* CreateMainMenu(UnkGuiRoot* root, const CStrId& name, PropertyBag* bag) {
    UnkWeakTarget* object = static_cast<UnkWeakTarget*>(AllocateObject(0x558, 0xc));
    fn_7100b34488(reinterpret_cast<UnkMainMenu_lb34488*>(object));
    if (object)
        object->vf_0x18();
    fn_7101192420(root, reinterpret_cast<UnkMenuItem_ovb0186*>(object), &name, bag);
    return object;
}

bool fn_7101191cc0(void* owner, void* arg) {
    UnkMenuOwner_l191cc0* self = static_cast<UnkMenuOwner_l191cc0*>(owner);
    const char** args = static_cast<const char**>(arg);
    PropertyBag bag;
    fn_710050f4ac(&bag, CStrId("Enabled", true), true);
    fn_710050f4ac(&bag, CStrId("Focusable", true), true);

    UnkGuiRoot* root = g_unk_717271e8f8;
    UnkGuiHandle debug_menu =
        fn_71011b6030(root, CRntString("DebugMenu"), CRntString("gui/scripts/msemenu_mainmenu.lua"), &bag);
    if (UnkGuiDisplayObject* object = debug_menu.Get()) {
        WeakHandle* handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(object));
        AssignRef(&self->field_0x68, handle);
        fn_71011cde44(Target(handle), 2);
        reinterpret_cast<UnkOffsetObject_l191cc0*>(self->field_0x68->target)->SetOffset(-140.0f, 0);
        HideBackgrounds(Target(self->field_0x68));
        fn_71011d968c(g_unk_717271e8f8->root_object, Target(self->field_0x68));
    }

    WeakHandle* handle;
    {
        UnkGuiRoot* main_root = g_unk_717271e8f8;
        CStrId main_menu_id("MainMenu", true);
        UnkWeakTarget* menu_object = CreateMainMenu(main_root, main_menu_id, &bag);
        handle = GetWeakHandle(menu_object);
        AssignRef(&self->field_0x70, handle);
    }
    fn_71011cde44(Target(self->field_0x70), 2);
    fn_71011d968c(g_unk_717271e8f8->root_object, Target(self->field_0x70));
    self->field_0x50 = Target(self->field_0x70);
    fn_7100e02988(g_unk_7101d47310, self->field_0x50);

    if (!*args || !**args) {
        fn_7100b35704(AsMainMenu(self->field_0x50), 1, true);
    } else {
        bool debug_mode = g_unk_71726bc570->field_0xb8;
        base::reflection::ReflectedObject* menu = AsMainMenu(self->field_0x50);
        if (debug_mode)
            fn_7100b35704(menu, 0xc, true);
        else
            fn_7100b35704(menu, 3, true);
    }
    return self->field_0x50 != nullptr;
}

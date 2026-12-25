// Unit 2744 (gui/scripts/guimanager.lua): creates a GUI object by class name, names it, applies its properties
// and queues it for updating when it needs it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;

// What a class descriptor gives: the object's size and its in-place constructor.
struct UnkGuiTypeView {
    u8 pad_0x0[0x18];
    u64 size;
    u8 pad_0x20[0x8];
    void (*construct)(void* object);
};

// The created object, as far as this function uses it.
struct UnkGuiCreatedObject {
    u8 pad_0x0[0x130];
    CStrId name;
    u8 pad_0x138[0x4c];
    bool field_0x184;
    u8 pad_0x185[2];
    bool queued;  // 0x187: in the update list
    bool field_0x188;
};
static_assert(__builtin_offsetof(UnkGuiCreatedObject, field_0x188) == 0x188, "UnkGuiCreatedObject placeholder layout");

struct UnkGuiObjectFactory {
    u8 pad_0x0[0xa0];
    base::global::CRntVector<UnkGuiCreatedObject*> queue;
};
static_assert(__builtin_offsetof(UnkGuiObjectFactory, queue) == 0xa0, "UnkGuiObjectFactory placeholder layout");

struct PropertyBag;
struct UnkGuiRoot;

// The registered class of that name, null when there is none or the entry is another kind of type.
static inline const ReflectedObject* FindClass(const CRntString& name) {
    UnkVersionRegistry* registry = g_unk_7101d4c8d0;
    u64 id;
    fn_7100066630(&id, &name);
    const ReflectedObject* found = reinterpret_cast<const ReflectedObject*>(fn_71000a5118(registry, &id));
    if (!found || !fn_710009d50c(found->refl_GetDynamicClass(), fn_7100096100()))
        return nullptr;
    return found;
}

// Creates an instance of the class when it is a display object.
static inline UnkGuiCreatedObject* CreateObject(const ReflectedObject* found) {
    const UnkGuiTypeView* view = reinterpret_cast<const UnkGuiTypeView*>(found);
    void* p = nullptr;
    if (fn_710009d50c(reinterpret_cast<const CType*>(found), reinterpret_cast<const CType*>(fn_71011c3868())) &&
        view->construct) {
        p = GetDefaultAllocator()->Allocate(view->size, 8, 0xc);
        if (p)
            view->construct(p);
    }
    return static_cast<UnkGuiCreatedObject*>(p);
}

static inline bool NeedsUpdate(UnkGuiCreatedObject* object) {
    UnkGuiDisplayObject* display = reinterpret_cast<UnkGuiDisplayObject*>(object);
    if (object->field_0x188 || object->field_0x184)
        return true;
    if (!fn_71011cde14(display)->field_0x3c)
        return false;
    return fn_71011ceac0(display) || fn_71011ceb34(display);
}

// Adds the object to the factory's update list unless it is in it or needs no update.
static inline void Enqueue(UnkGuiObjectFactory* self, UnkGuiCreatedObject* object) {
    if (object->queued || !NeedsUpdate(object))
        return;
    self->queue.PushBack(object);
    object->queued = true;
}

UnkGuiDisplayObject* fn_71011b5aa4(UnkGuiRoot* root, const CStrId& name, const CRntString& class_name,
                                   PropertyBag* properties) {
    UnkGuiObjectFactory* self = reinterpret_cast<UnkGuiObjectFactory*>(root);
    CRntString full_name = CRntString_ConcatCStringFirst("GUI::", &class_name);
    const ReflectedObject* found = FindClass(full_name);
    if (!found)
        return nullptr;
    UnkGuiCreatedObject* object = CreateObject(found);
    UnkGuiDisplayObject* display = reinterpret_cast<UnkGuiDisplayObject*>(object);
    if (object) {
        object->name = name;
        if (properties)
            fn_71011cd424(display, properties);
    }
    Enqueue(self, object);
    return display;
}

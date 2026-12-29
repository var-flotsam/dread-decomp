// GUI::CDisplayObjectContainer unit (tools/tu_map.py, the name from reflection): reflected functions
// of the container at 8 that return a child (a pointer, described by fn_7100fc036c): the first child
// in the list at +0x1d0 whose id at +0x130 is the argument's, or what fn_71011d9780 finds for a u32
// and a second argument (null when it has no type); and one that passes the child at the u32 index
// given to the GUI root's fn_71011b57c4 and returns true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGuiRoot.h"
#include "game/lua_lib.h"
#include "reflected/GUI/CDisplayObjectContainer.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

void* CDisplayObjectContainer_CreateIndexedChildOfClass(char* self, u32 index, void* arg);

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

static inline UnkReflValue ReturnPtr_b40a3(void*& v) {
    const CType* type = fn_7100fc036c();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}

UnkReflValue fn_71011dc494(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<GUI::CDisplayObjectContainer*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    UnkReflValue* a = args[0];
    const u64* id = static_cast<const u64*>(ArgPtr_b40a3(a));
    base::global::CPooledList<GUI::CDisplayObject*>::Node* it = target->lstChildren.head;
    GUI::CDisplayObject* v;
    if (!it) {
        v = nullptr;
    } else {
        do {
            v = it->value;
            it = it->next;
            if (reinterpret_cast<const u64&>(v->sID) != *id)
                v = nullptr;
        } while (it && !v);
    }
    void* found = v;
    return ReturnPtr_b40a3(found);
}

UnkReflValue fn_71011dc794(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* target = static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    u32 index = *base::reflection::refl_ArgValue<u32>(&a[0]);
    void* p1 = ArgPtr_b40a3(&a[1]);
    void* v = CDisplayObjectContainer_CreateIndexedChildOfClass(target, index, p1);
    return ReturnPtr_b40a3(v);
}

static inline GUI::CDisplayObject* ChildAt_b40a3(GUI::CDisplayObjectContainer* self, u32 index) {
    base::global::CPooledList<GUI::CDisplayObject*>::Node* it = self->lstChildren.head;
    for (u32 i = 0; i < index; ++i)
        it = it->next;
    return it->value;
}

UnkReflValue fn_71011dc848(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    auto* target = static_cast<GUI::CDisplayObjectContainer*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    u32 index = *base::reflection::refl_ArgValue<u32>(a);
    fn_71011b57c4(g_unk_717271e8f8, ChildAt_b40a3(target, index));
    bool done = true;
    const CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &done, false);
    return r;
}

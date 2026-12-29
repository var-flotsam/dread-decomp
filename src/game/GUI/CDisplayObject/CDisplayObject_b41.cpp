// GUI::CDisplayObject unit (tools/tu_map.py, the name from reflection): a reflected getter that returns a copy of the
// CStrId at +0x18 of the object at 8 as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "reflected/GUI/CDisplayObject.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue CDisplayObject_InvokeGetter_sSkinName(void*, char* obj) {
    auto* target = static_cast<GUI::CDisplayObject*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    base::global::CStrId value = target->sSkinName;
    const base::reflection::CType* type = base::reflection::ValueType<base::global::CStrId>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

// The name (the first member) of the GUI frame the object's frame key (+0xb0) names
// (fn_71011b7a4c on the GUI root), or the empty id when there is none, as a reflected string id.

UnkReflValue CDisplayObject_InvokeGetter_StageID(void*, char* obj) {
    auto* target = static_cast<GUI::CDisplayObject*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    UnkGuiFrame* frame = fn_71011b7a4c(g_unk_717271e8f8, target->local_state.stage_key);
    const base::global::CStrId* source =
        frame ? reinterpret_cast<const base::global::CStrId*>(frame) : &base::global::CStrId::Empty();
    base::global::CStrId value = *source;
    const base::reflection::CType* type = base::reflection::ValueType<base::global::CStrId>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

// The string id fn_71011dcc54 makes from what fn_71011dccfc gives for the object at +0x128, or the
// empty id when there is none, as a reflected string id.
void* fn_71011dccfc(void* self);
base::global::CStrId fn_71011dcc54(void* self);

UnkReflValue CDisplayObject_InvokeGetter_State(void*, char* obj) {
    auto* target = static_cast<GUI::CDisplayObject*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    void* parent = target->state_object;
    base::global::CStrId value =
        parent ? fn_71011dcc54(fn_71011dccfc(parent)) : base::global::CStrId(base::global::CStrId::Empty());
    const base::reflection::CType* type = base::reflection::ValueType<base::global::CStrId>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

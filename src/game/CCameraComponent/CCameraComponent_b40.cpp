// CCameraComponent unit (tools/tu_map.py, the name from reflection): a reflected function that passes
// its first two arguments (null when an argument has no type; inline, or behind a pointer for values
// over 8 bytes or kind 1) to fn_71010e655c on the first parameter and returns the int 0 as a reflected
// value; and a getter of the entry stored under the id given (parallel arrays of values at +0x80 and
// keys at +0x88, count at +0x90 of the component at 8), null when there is none, described by
// fn_71010df6c0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCameraComponent.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

s32 fn_71010e655c(void* self, void* stream, UnkReflValue* out);

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71010e7860(char* self, void*, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* target = self;
    void* p0 = ArgPtr_b40a3(&a[0]);
    void* p1 = ArgPtr_b40a3(&a[1]);
    fn_71010e655c(target, p0, static_cast<UnkReflValue*>(p1));
    s32 v = 0;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}

static inline CCameraCtrl** Find_b40a3(CCameraComponent* self, const u64* id) {
    auto& entries = self->ctrls;
    for (CStrId* k = entries.keys; k != entries.keys + entries.count; ++k) {
        if (*reinterpret_cast<const u64*>(k) == *id)
            return entries.values + (k - entries.keys);
    }
    return entries.values + entries.count;
}

UnkReflValue fn_71010e791c(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    auto* target = static_cast<CCameraComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    const u64* id = static_cast<const u64*>(ArgPtr_b40a3(a));
    CCameraCtrl** it = Find_b40a3(target, id);
    CCameraCtrl* v = it == target->ctrls.End() ? nullptr : *it;
    const base::reflection::CType* type = fn_71010df6c0();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}

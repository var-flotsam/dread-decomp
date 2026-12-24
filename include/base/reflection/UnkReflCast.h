#pragma once

// Checked casts of reflected objects (ReflectedObject, CClass.h): the object's class (vtable
// slot 0) is tested against a class descriptor with fn_710009d50c (an is-kind-of test). Overrides that call their base and
// then cache a cast pointer are instantiated per copy by tools/gen_clones.py. Names are
// placeholders inferred from the code.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

// The is-kind-of test: whether `type` is `base` or derives from it, walking CType::m_parent
// (src/base/reflection/fn_710009d50c.cpp). Canonical declaration: include this header, never redeclare.
bool fn_710009d50c(const base::reflection::CType* type, const base::reflection::CType* base);
bool fn_710009d52c(const base::reflection::CType* type, const base::reflection::CType* current);
void fn_71000a1c60(base::reflection::UnkReflValue* value);
void fn_71000a1cc8(base::reflection::UnkReflValue* value, const base::reflection::CType* type, const void* object);

namespace base::reflection {

// type(): the target class's descriptor; base(...): the overridden method.
template <class Tag>
struct UnkCastTraits;

template <class Tag>
ReflectedObject* refl_CastTo(ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), UnkCastTraits<Tag>::type()) ? obj : nullptr;
}

// Calls the base method, then caches the argument at `Offset` if it is non-null, cast to the
// target class (fn_71003bdae8 and its copies).
template <class Tag, u32 Offset>
void refl_CallAndCastArg(char* self, ReflectedObject* arg) {
    UnkCastTraits<Tag>::base(self, arg);
    if (arg)
        *reinterpret_cast<ReflectedObject**>(self + Offset) = refl_CastTo<Tag>(arg);
}

// Calls the base method, then caches the object at `Src` at `Dst`, cast to the target class
// (fn_71002fd6bc and its copies).
template <class Tag, u32 Src, u32 Dst>
bool refl_CallAndCastField(char* self) {
    bool r = UnkCastTraits<Tag>::base(self);
    ReflectedObject* o = *reinterpret_cast<ReflectedObject**>(self + Src);
    *reinterpret_cast<ReflectedObject**>(self + Dst) = o ? refl_CastTo<Tag>(o) : nullptr;
    return r;
}

// The same, true only when the base method succeeded and the object was of the target class.
template <class Tag, u32 Src, u32 Dst>
bool refl_CallAndCastFieldBoth(char* self) {
    bool r = UnkCastTraits<Tag>::base(self);
    ReflectedObject* o = *reinterpret_cast<ReflectedObject**>(self + Src);
    ReflectedObject* p = o ? refl_CastTo<Tag>(o) : nullptr;
    *reinterpret_cast<ReflectedObject**>(self + Dst) = p;
    return r & (p != nullptr);
}

// The same as refl_CallAndCastField, then copies the word at `From` of the cast object to `To`
// (read even when the cast gave null, as in the original).
template <class Tag, u32 Src, u32 Dst, u32 From, u32 To>
bool refl_CallAndCastFieldWord(char* self) {
    bool r = UnkCastTraits<Tag>::base(self);
    ReflectedObject* o = *reinterpret_cast<ReflectedObject**>(self + Src);
    ReflectedObject* p = o ? refl_CastTo<Tag>(o) : nullptr;
    *reinterpret_cast<ReflectedObject**>(self + Dst) = p;
    *reinterpret_cast<u32*>(self + To) = *reinterpret_cast<u32*>(reinterpret_cast<char*>(p) + From);
    return r;
}

// The same as refl_CallAndCastField, then clears the flag at `Flags` and sets the one after it (one halfword
// store).
template <class Tag, u32 Src, u32 Dst, u32 Flags>
bool refl_CallAndCastFieldFlags(char* self) {
    bool r = UnkCastTraits<Tag>::base(self);
    ReflectedObject* o = *reinterpret_cast<ReflectedObject**>(self + Src);
    *reinterpret_cast<ReflectedObject**>(self + Dst) = o ? refl_CastTo<Tag>(o) : nullptr;
    *reinterpret_cast<u16*>(self + Flags) = 0x100;
    return r;
}

// Stores `obj` in the reflected value at +0x18: assigned into the value it owns, which keeps its type, when
// that type is obj's dynamic type (and has a copy assignment) or accepts it (fn_71000a1cc8), else by
// destroying the value and building a copy of `obj` with its dynamic type (fn_71002fa764 and its identical
// copies).
template <class Tag>
void refl_SetDynamicValue(char* self, ReflectedObject* obj) {
    UnkReflValue* v = reinterpret_cast<UnkReflValue*>(self + 0x18);
    const CType* t = obj->refl_GetDynamicClass();
    const CType* cur = v->type;
    if (cur && v->by_reference == 0 &&
        (cur == t ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(t) + 0x48) != nullptr
                  : fn_710009d52c(t, cur))) {
        fn_71000a1cc8(v, t, obj);
    } else {
        fn_71000a1c60(v);
        fn_71000a18d4(v, t, obj, false);
    }
}

}  // namespace base::reflection

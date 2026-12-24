#pragma once

// How a reflected class is described in src/reflection/ (tools/gen_reflection.py writes these).
//
// A generated source has its classes in one of three forms: all declared (each class is declared in a
// header under include/reflected/ and its reflection functions are its members, static but for the
// virtual refl_GetDynamicClass; see DREAD_REFLECTED_DECLARED_CLASS below), all in the namespace form, or
// both. In the namespace form the
// class isn't declared to the source, so its reflection functions live in a namespace with the class's
// own name: `namespace CActor { const CClass* refl_GetClass(); }`. A namespace and a class mangle the
// same way, so these are the symbols the class's own static members would be, and the names
// data/functions/ gives them (T::refl_GetClass, T::refl_Equals, ...). A namespace-form use looks like
// this:
//
//     namespace CAIAimAction {
//     bool refl_Equals(const void* a, const void* b) { return a == b; }
//     s32 refl_Hash() { return -1; }
//     const CType& refl_TypeOf(const void* obj) { return ClassOfDestructorFirst(obj); }
//     void refl_Construct(void* obj);
//     void refl_Destroy(void* obj) { DestroyDestructorFirst(obj); }
//     void refl_AddAttributes(CClass* cls) { ... }
//     void refl_AddFields(CClass*) {}
//     struct refl_Description : ClassDescription {
//         static constexpr u64 size = 0xd0;
//         static constexpr auto equals = &refl_Equals;
//         ...
//     };
//     }  // namespace CAIAimAction
//     DREAD_REFLECTED_CLASS(CAIAimAction, CAIAction);
//
// The descriptor's per-type functions (CType+0x28..+0x68) are the class's value operations. Their
// roles come from how the engine calls them (CClass.h has the slot types); a class lacks the ones its
// description leaves out. A function declared and not defined in a source is defined in another.
//
// Names, layouts and comments in this file: (checked #1409)

#include "base/reflection/CClass.h"
#include "types.h"

namespace base::reflection {

// The default description: every operation absent, not abstract. A class's description derives from
// it and names the operations it has.
struct ClassDescription {
    static constexpr bool abstract = false;
    // Whether two values are equal (CType+0x58): most reflected classes compare the two addresses only, or answer
    // false; 246 of 2,916 compare the contents (base::core::AssetName, the collections' KeyElementValue<T>).
    static constexpr bool (*equals)(const void* a, const void* b) = nullptr;
    // A value's hash (CType+0x60): an enum returns its value; every class returns -1.
    static constexpr s32 (*hash)() = nullptr;
    // A value's dynamic type (CType+0x68).
    static constexpr const CType& (*type_of)(const void* obj) = nullptr;
    // Default-constructs a value in place (CType+0x28).
    static constexpr void (*construct)(void* obj) = nullptr;
    // Copy- and move-constructs a value in place (CType+0x30, +0x38); many classes name functions that do nothing.
    static constexpr void (*copy_construct)(void* dst, const void* src) = nullptr;
    static constexpr void (*move_construct)(void* dst, const void* src) = nullptr;
    // Destroys a value in place (CType+0x40).
    static constexpr void (*destroy)(void* obj) = nullptr;
    // Copy- and move-assign a value and return the destination (CType+0x48, +0x50). Each slot is null when the
    // description names no function; many classes name one that assigns nothing and returns nullptr.
    static constexpr void* (*copy_assign)(void* dst, const void* src) = nullptr;
    static constexpr void* (*move_assign)(void* dst, const void* src) = nullptr;
};

// A reflected object's class and destructor, through its virtual table. Most classes put the class
// getter in slot 0 and the destructor after it; a few (the AI and Samus actions, the media streams)
// start with the destructor and have the getter in slot 3 (ReflectedObject and
// ReflectedObjectDestructorFirst in CClass.h).
inline const CType& ClassOf(const void* obj) {
    return *static_cast<const ReflectedObject*>(obj)->refl_GetDynamicClass();
}
inline const CType& ClassOfDestructorFirst(const void* obj) {
    return *static_cast<const ReflectedObjectDestructorFirst*>(obj)->refl_GetDynamicClass();
}
inline void Destroy(void* obj) {
    static_cast<ReflectedObject*>(obj)->~ReflectedObject();
}
inline void DestroyDestructorFirst(void* obj) {
    static_cast<ReflectedObjectDestructorFirst*>(obj)->~ReflectedObjectDestructorFirst();
}

}  // namespace base::reflection

// The class getter (T::refl_GetClass) and descriptor constructor (CClass's constructor for
// T::refl_Description, which data/functions/ names T::refl_InitClass) of T; PARENT is
// the parent class. T is a namespace holding the class's reflection functions (the macros below that
// open `namespace T`) or a declared class with them as static members (DREAD_REFLECTED_DECLARED_CLASS);
// either way T::refl_Description and the functions it names (T::refl_AddAttributes, ...) are found in T.
// The getter returns a guarded static descriptor built from T's name, the parent's descriptor and
// T's attribute and member-field functions (CType+0x70, CClass+0xe0). The descriptor constructor
// is CClass's constructor for T, instantiated out of line as the original keeps it.
#define DREAD_REFL_GETTER_BODY_(T, NAME_ID, PARENT_EXPR)                                                \
    DREAD_REFL_GETTER_LINKAGE const base::reflection::CClass* T::refl_GetClass() {                      \
        static base::reflection::CClass s_class(NAME_ID, PARENT_EXPR, &T::refl_AddAttributes,           \
                                                &T::refl_AddFields,                                     \
                                                static_cast<T::refl_Description*>(nullptr));            \
        return &s_class;                                                                                \
    }                                                                                                   \
    DREAD_REFLECTED_DESCRIPTOR(T)

#define DREAD_REFLECTED_CLASS(T, PARENT)                                                                \
    namespace PARENT {                                                                                  \
    const base::reflection::CClass* refl_GetClass();                                                    \
    }                                                                                                   \
    namespace T {                                                                                       \
    const base::reflection::CClass* refl_GetClass();                                                    \
    }                                                                                                   \
    DREAD_REFL_GETTER_BODY_(T, base::global::CStrId(#T, true), PARENT::refl_GetClass())

// The same for a class in the namespace form whose parent is a declared class (below): the parent's getter
// is the static member its header declares, so no namespace of the parent's name is opened.
#define DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT(T, PARENT)                                           \
    namespace T {                                                                                       \
    const base::reflection::CClass* refl_GetClass();                                                    \
    }                                                                                                   \
    DREAD_REFL_GETTER_BODY_(T, base::global::CStrId(#T, true), PARENT::refl_GetClass())

// A class with no parent descriptor.
#define DREAD_REFLECTED_ROOT_CLASS(T)                                                                   \
    namespace T {                                                                                       \
    const base::reflection::CClass* refl_GetClass();                                                    \
    }                                                                                                   \
    DREAD_REFL_GETTER_BODY_(T, base::global::CStrId(#T, true), nullptr)

// Variants with the name's constructor inlined (a few base library types, see StrIdInline).
#define DREAD_REFLECTED_CLASS_INLINE_NAME(T, PARENT)                                                    \
    namespace PARENT {                                                                                  \
    const base::reflection::CClass* refl_GetClass();                                                    \
    }                                                                                                   \
    namespace T {                                                                                       \
    const base::reflection::CClass* refl_GetClass();                                                    \
    }                                                                                                   \
    DREAD_REFL_GETTER_BODY_(T, base::global::CStrId(base::global::StrIdInline{}, #T, true),           \
                            PARENT::refl_GetClass())
#define DREAD_REFLECTED_ROOT_CLASS_INLINE_NAME(T)                                                       \
    namespace T {                                                                                       \
    const base::reflection::CClass* refl_GetClass();                                                    \
    }                                                                                                   \
    DREAD_REFL_GETTER_BODY_(T, base::global::CStrId(base::global::StrIdInline{}, #T, true), nullptr)

// The descriptor constructor (CClass's constructor for T::refl_Description), as the getter macros instantiate it; on its own
// for a class with no generated getter. T may be a template instance with commas in its arguments.
#define DREAD_REFLECTED_DESCRIPTOR(...)                                                                 \
    template base::reflection::CClass::CClass(const base::global::CStrId&,                             \
                                              const base::reflection::CClass*,                         \
                                              base::reflection::ClassSetupFn,                            \
                                              base::reflection::ClassSetupFn, __VA_ARGS__::refl_Description*)

// A class declared to its reflection source (a header tools/gen_classes.py writes under include/reflected/):
// its reflection functions are its own members, which the class declares (those it has, and its
// `struct refl_Description`), all static but refl_GetDynamicClass, a virtual member (the class getter in slot 0
// of the virtual table its root class declares) where the class has its own; its source defines them out of the
// class (`void CCameraFX::refl_AddFields(
// CClass* cls) { ... }`). The symbols are the namespace form's: a namespace and a class mangle the same way.
// A field's offset is offsetof(T, member). T has a virtual table and so no standard layout, where offsetof is
// conditionally supported; Clang and GCC give the Itanium layout's offset, as the reflection itself records.
// The header and the reflection source each allow it (-Winvalid-offsetof) only where they use it.

// The getter and descriptor constructor of a declared class T (above); PARENT is its base class.
#define DREAD_REFLECTED_DECLARED_CLASS(T, PARENT)                                                       \
    DREAD_REFL_GETTER_BODY_(T, base::global::CStrId(#T, true), PARENT::refl_GetClass())
#define DREAD_REFLECTED_DECLARED_ROOT_CLASS(T)                                                          \
    DREAD_REFL_GETTER_BODY_(T, base::global::CStrId(#T, true), nullptr)

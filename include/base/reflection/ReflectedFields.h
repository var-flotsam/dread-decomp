#pragma once

// Member fields of a reflected class, as its refl_AddFields registers them (src/reflection/,
// base/reflection/ReflectedClass.h). One line per field:
//
//     DREAD_REFLECTED_FIELD(f32, "fSteeringSpeed", 0x510, (DefaultValue, 1.0f), (MinValue, 0.0f));
//     DREAD_REFLECTED_PROPERTY(f32, "fCurrentAutoAimWidth", (DefaultValue, 0.0f));
//     DREAD_REFLECTED_FIELD_OF("CGameLink<CActor>", "wpPathToFollow", 0x1350);
//
// registers the member at that offset under its name and type, then adds the field's attributes,
// each under its key (attr:: below). The name's string id lives only for the registration, which is
// why this is a statement-like macro and not a function. It is used in refl_AddFields(CClass* cls).

#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU36.h"  // base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object, EditorModeDataFlow's enum type
#include "game/UnkTU89.h"  // base::reflection::TypeObject<base::serialization::EPersistence>::object, Persistence's enum type
#include "types.h"

#include <type_traits>

// The field's attributes follow as (key, value) pairs, each added in a statement of its own as the
// original does (a value's temporary ends with its statement).
#define DREAD_REFLECTED_FIELD(T, NAME, OFFSET, ...) DREAD_REFL_FIELD_(T, NAME, OFFSET, -1, -1, __VA_ARGS__)

// A property: a field with no offset, read and written through the two functions registered just
// before it (its getter, then its setter), or with only a getter.
#define DREAD_REFLECTED_PROPERTY(T, NAME, ...)                                                         \
    DREAD_REFL_FIELD_(T, NAME, 0xffffffff, cls->m_functions.size() - 2, cls->m_functions.size() - 1, \
                      __VA_ARGS__)
#define DREAD_REFLECTED_READ_ONLY_PROPERTY(T, NAME, ...)                                               \
    DREAD_REFL_FIELD_(T, NAME, 0xffffffff, cls->m_functions.size() - 1, -1, __VA_ARGS__)

// A field typed by a type object a static initialiser builds, by the type's name: the generated
// src/reflection/ReflectedTypes.h, which a file using this includes, looks the name up.
// Its integer attribute values (an enum's default) are values of that type.
#define DREAD_REFLECTED_FIELD_OF(TYPE_NAME, NAME, OFFSET, ...)                                         \
    DREAD_REFL_FIELD_TYPED_(base::reflection::TypeConstant<base::reflection::TypeNamed(TYPE_NAME)>::value, \
                            NAME, OFFSET, -1, -1, __VA_ARGS__)

// A reflected function of the class, named NAME: the statement or block that follows describes it through
// `fn` (its name, return type, parameters, invoker and attributes), and runs unless the class already has one by that name.
#define DREAD_REFLECTED_FUNCTION(NAME) \
    if (base::reflection::CFunction* fn = AddReflectedFunction(cls, base::global::CStrId(NAME, true)))

// How a reflected function gives its result: the two flags of its CFunction (returns_reference and
// returns_const, base/reflection/ReflectedAttributes.h; the names are inferred there), as one word of a
// registration. A function that returns nothing is ByValue.
namespace base::reflection {
struct ResultPassing {
    bool reference;
    bool is_const;
};
inline constexpr ResultPassing ByValue{false, false};
inline constexpr ResultPassing ByConstValue{false, true};
inline constexpr ResultPassing ByReference{true, false};
inline constexpr ResultPassing ByConstReference{true, true};
}  // namespace base::reflection

// The description a registration gives `fn` in place: its name (the string it is registered under), return
// type, how the result is given (ByValue, ByConstValue, ByReference or ByConstReference) and invoker (the
// function that calls the accessor, a base::reflection::FunctionInvoker), set in this order.
#define DREAD_REFLECTED_FUNCTION_DESCRIPTION(NAME, RETURN_TYPE, RESULT, INVOKER) \
    fn->name.ReleaseAndTake(base::global::CStrId(NAME, true));                     \
    fn->return_type = RETURN_TYPE;                                                 \
    fn->returns_reference = base::reflection::RESULT.reference;                    \
    fn->returns_const = base::reflection::RESULT.is_const;                         \
    fn->invoker_data = nullptr;                                                    \
    fn->invoker = &INVOKER

// A reflected function whose registration is its description alone, in one line.
#define DREAD_REFLECTED_FUNCTION_OF(NAME, RETURN_TYPE, RESULT, INVOKER) \
    DREAD_REFLECTED_FUNCTION(NAME) { DREAD_REFLECTED_FUNCTION_DESCRIPTION(NAME, RETURN_TYPE, RESULT, INVOKER); }

// A field holding an object of reflected class T (its descriptor from T::refl_GetClass).
#define DREAD_REFLECTED_CLASS_FIELD(T, NAME, OFFSET, ...)                                              \
    DREAD_REFL_FIELD_OF_(T::refl_GetClass(), NAME, OFFSET, -1, -1, __VA_ARGS__)

#define DREAD_REFL_FIELD_(T, NAME, OFFSET, GETTER, SETTER, ...)                                        \
    DREAD_REFL_FIELD_OF_(base::reflection::ValueType<T>(), NAME, OFFSET, GETTER, SETTER, __VA_ARGS__)
#define DREAD_REFL_FIELD_OF_(TYPE, NAME, OFFSET, GETTER, SETTER, ...)                                  \
    do {                                                                                               \
        [[maybe_unused]] constexpr const base::reflection::CType* field_type_ = nullptr;                \
        constexpr bool field_typed_ = false;                                                           \
        [[maybe_unused]] base::reflection::CVariable* field_ =                                      \
            AddReflectedField(cls, base::global::CStrId(NAME, true), TYPE, OFFSET, GETTER, SETTER);        \
        DREAD_REFL_ATTRS_(DREAD_REFL_NARGS_(__VA_ARGS__), __VA_ARGS__)                                 \
    } while (false)
#define DREAD_REFL_FIELD_TYPED_(TYPE, NAME, OFFSET, GETTER, SETTER, ...)                               \
    do {                                                                                               \
        [[maybe_unused]] constexpr const base::reflection::CType* field_type_ = TYPE;                   \
        constexpr bool field_typed_ = true;                                                            \
        [[maybe_unused]] base::reflection::CVariable* field_ =                                      \
            AddReflectedField(cls, base::global::CStrId(NAME, true), field_type_, OFFSET, GETTER, SETTER); \
        DREAD_REFL_ATTRS_(DREAD_REFL_NARGS_(__VA_ARGS__), __VA_ARGS__)                                 \
    } while (false)

// A string literal's value is the pointer it decays to.
#define DREAD_REFL_ATTR_(KEY, ...)                                                                     \
    base::reflection::AddAttribute<std::decay_t<decltype(__VA_ARGS__)>, field_typed_>(field_->attrs, field_type_, \
                                                                       base::reflection::attr::KEY(),  \
                                                                       __VA_ARGS__);
#define DREAD_REFL_NARGS_(...) DREAD_REFL_NARGS_I_(_, ##__VA_ARGS__, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)
#define DREAD_REFL_NARGS_I_(_0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, N, ...) N
#define DREAD_REFL_ATTRS_(N, ...) DREAD_REFL_ATTRS_I_(N, __VA_ARGS__)
#define DREAD_REFL_ATTRS_I_(N, ...) DREAD_REFL_ATTRS_##N(__VA_ARGS__)
#define DREAD_REFL_ATTRS_0(...)
#define DREAD_REFL_ATTRS_1(A) DREAD_REFL_ATTR_ A
#define DREAD_REFL_ATTRS_2(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_1(__VA_ARGS__)
#define DREAD_REFL_ATTRS_3(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_2(__VA_ARGS__)
#define DREAD_REFL_ATTRS_4(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_3(__VA_ARGS__)
#define DREAD_REFL_ATTRS_5(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_4(__VA_ARGS__)
#define DREAD_REFL_ATTRS_6(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_5(__VA_ARGS__)
#define DREAD_REFL_ATTRS_7(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_6(__VA_ARGS__)
#define DREAD_REFL_ATTRS_8(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_7(__VA_ARGS__)
#define DREAD_REFL_ATTRS_9(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_8(__VA_ARGS__)
#define DREAD_REFL_ATTRS_10(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_9(__VA_ARGS__)
#define DREAD_REFL_ATTRS_11(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_10(__VA_ARGS__)
#define DREAD_REFL_ATTRS_12(A, ...) DREAD_REFL_ATTR_ A DREAD_REFL_ATTRS_11(__VA_ARGS__)

namespace base::reflection {

// A type object as a compile-time constant (DREAD_REFLECTED_FIELD_OF).
template <const CType* TYPE>
struct TypeConstant {
    static_assert(TYPE != nullptr, "no type object of that name in src/reflection/ReflectedTypes.h");
    static constexpr const CType* value = TYPE;
};

// Adds one attribute of a field. In a field typed by a type object (TYPED), an integer value is a
// value of that type, added under it; so is an enumerator of the field's enum (four bytes, as the integer).
template <class T, bool TYPED>
inline void AddAttribute(Attributes& attrs, const CType* field_type, const AttributeKey& key, const T& value) {
    if constexpr (TYPED && (std::is_same_v<T, s32> || std::is_enum_v<T>))
        attrs.Add<T>(key, field_type, value);
    else
        attrs.Add<T>(key, value);
}
template <class T, bool TYPED>
inline void AddAttribute(Attributes& attrs, const CType*, const TypedAttrKey& key, const T& value) {
    attrs.Add<T>(key, value);
}

}  // namespace base::reflection

// The keys whose values are of their own enum type, with that type (TypedAttrKey); the other keys are
// declared by name in base/reflection/ReflectedAttributes.h.
namespace base::reflection::attr {
inline TypedAttrKey Persistence() { return {PersistenceKey(), &base::reflection::TypeObject<base::serialization::EPersistence>::object}; }
inline TypedAttrKey EditorModeDataFlow() { return {EditorModeDataFlowKey(), &base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object}; }
}  // namespace base::reflection::attr

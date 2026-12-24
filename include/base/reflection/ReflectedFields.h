// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// Member fields of a reflected class, as its refl_AddFields registers them (src/reflection/,
// base/reflection/ReflectedClass.h). One line per field:
//
//     DREAD_REFLECTED_FIELD(f32, "fSteeringSpeed", 0x510, (DefaultValue, 1.0f), (MinValue, 0.0f));
//     DREAD_REFLECTED_PROPERTY(f32, "fCurrentAutoAimWidth", (DefaultValue, 0.0f));
//     DREAD_REFLECTED_FIELD_OF("CGameLink<CActor>", "wpPathToFollow", 0x1350, (eLinkTarget, SLinkType::ELinkType::ACTOR));
//
// registers the member at that offset under its name and type, then adds the field's attributes,
// each under its key (attr:: below; element:: before the key gives it to a collection's elements). The name's string id lives only for the registration, which is
// why this is a statement-like macro and not a function. It is used in refl_AddFields(CClass* cls).

#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU36.h"  // g_type_gameeditor_EEditorModeDataFlow, EditorModeDataFlow's enum type
#include "game/UnkTU89.h"  // g_type_base_serialization_EPersistence, Persistence's enum type
#include "types.h"

#include <type_traits>

// The field's attributes follow as (key, value) pairs, each added in a statement of its own as the
// original does (a value's temporary ends with its statement).
#define DREAD_REFLECTED_FIELD(T, NAME, OFFSET, ...) DREAD_REFL_FIELD_(T, NAME, OFFSET, -1, -1, __VA_ARGS__)

// A property: a field with no offset, read and written through the two functions registered just
// before it (its getter, then its setter), or with only a getter.
#define DREAD_REFLECTED_PROPERTY(T, NAME, ...)                                                         \
    DREAD_REFL_FIELD_(T, NAME, base::reflection::NoOffset, cls->m_functions.size() - 2, cls->m_functions.size() - 1, \
                      __VA_ARGS__)
#define DREAD_REFLECTED_READ_ONLY_PROPERTY(T, NAME, ...)                                               \
    DREAD_REFL_FIELD_(T, NAME, base::reflection::NoOffset, cls->m_functions.size() - 1, -1, __VA_ARGS__)

// A field typed by a type object a static initialiser builds, by the type's name: the generated
// src/reflection/ReflectedTypes.h, which a file using this includes, looks the name up.
// Its integer attribute values (an enum's default) are values of that type.
#define DREAD_REFLECTED_FIELD_OF(TYPE_NAME, NAME, OFFSET, ...)                                         \
    DREAD_REFL_FIELD_TYPED_(base::reflection::TypeConstant<base::reflection::TypeNamed(TYPE_NAME)>::value, \
                            NAME, OFFSET, -1, -1, __VA_ARGS__)
// The same for a property (DREAD_REFLECTED_PROPERTY).
#define DREAD_REFLECTED_PROPERTY_OF(TYPE_NAME, NAME, ...)                                              \
    DREAD_REFL_FIELD_TYPED_(base::reflection::TypeConstant<base::reflection::TypeNamed(TYPE_NAME)>::value, \
                            NAME, base::reflection::NoOffset, cls->m_functions.size() - 2,             \
                            cls->m_functions.size() - 1, __VA_ARGS__)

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
    base::reflection::AddAttribute<std::decay_t<decltype(__VA_ARGS__)>, field_typed_>(                 \
        base::reflection::AttributesFor<decltype(base::reflection::attr::KEY())>(field_), field_type_,  \
        base::reflection::attr::KEY(), __VA_ARGS__);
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

// The type object of enum T, for an attribute whose value is an enumerator of another type than its field's, such as
// what a link leads to (eLinkTarget): a source with one specialises this, and the value is added under it.
template <class T>
inline constexpr const CType* EnumType = nullptr;

// A key whose attribute goes to the elements of a collection field, not to the field (CVariable::element_attrs).
struct ElementAttrKey {
    const AttributeKey& key;
};
template <class Key>
inline Attributes& AttributesFor(CVariable* field) {
    if constexpr (std::is_same_v<Key, ElementAttrKey>)
        return field->element_attrs;
    else
        return field->attrs;
}

// Adds one attribute, of a field (or of its elements) typed `field_type`. In a field typed by a type object (TYPED), an
// integer value is a value of that type, added under it; so is an enumerator of the field's enum (four bytes, as the
// integer).
template <class T, bool TYPED>
inline void AddAttribute(Attributes& attrs, const CType* field_type, const AttributeKey& key, const T& value) {
    if constexpr (EnumType<T> != nullptr)
        attrs.Add<T>(key, EnumType<T>, value);
    else if constexpr (TYPED && (std::is_same_v<T, s32> || std::is_enum_v<T>))
        attrs.Add<T>(key, field_type, value);
    else
        attrs.Add<T>(key, value);
}
template <class T, bool TYPED>
inline void AddAttribute(Attributes& attrs, const CType*, const TypedAttrKey& key, const T& value) {
    attrs.Add<T>(key, value);
}
template <class T, bool TYPED>
inline void AddAttribute(Attributes& element_attrs, const CType* field_type, const ElementAttrKey& key, const T& value) {
    AddAttribute<T, false>(element_attrs, field_type, key.key, value);
}

// A function, or a property's getter and setter together, registered by a call that is inlined, where the macros above
// register it in place: the two differ in where the string ids are on the caller's stack (an inlined function's come
// first), and a class's registration uses the one its original code shows. AddFunction is static, so that a source's
// only call of it is inlined.
static inline void AddFunction(CClass* cls, const char* name, const CType* return_type, FunctionInvoker invoker) {
    DREAD_REFLECTED_FUNCTION_OF(name, return_type, ByValue, *invoker);
}
template <class T>  // the property's type
inline void AddAccessors(CClass* cls, const char* getter_name, FunctionInvoker getter, const char* setter_name,
                         void (*describe_setter)(CFunction* fn, const char* name)) {
    DREAD_REFLECTED_FUNCTION_OF(getter_name, ValueType<T>(), ByValue, *getter);
    DREAD_REFLECTED_FUNCTION(setter_name)
        describe_setter(fn, setter_name);
}

}  // namespace base::reflection

// The other keys are declared by name in base/reflection/ReflectedAttributes.h.
namespace base::reflection::attr {
// Two keys whose values are of an enum type, with that type.
inline TypedAttrKey Persistence() { return {PersistenceKey(), &g_type_base_serialization_EPersistence}; }
inline TypedAttrKey EditorModeDataFlow() { return {EditorModeDataFlowKey(), &g_type_gameeditor_EEditorModeDataFlow}; }
// Keys whose attribute goes to a collection's elements.
namespace element {
inline ElementAttrKey AfterElementDeserialization() { return {attr::AfterElementDeserialization()}; }
inline ElementAttrKey TypeSelectionEnabled() { return {attr::TypeSelectionEnabled()}; }
inline ElementAttrKey eLinkTarget() { return {attr::eLinkTarget()}; }
}  // namespace element
}  // namespace base::reflection::attr

#pragma once

// base::reflection::TypeConverter, a conversion between two reflected types (the name is inferred; the engine's is
// not known). The static initialisers fill one per direction (enum <-> int, unique_ptr<T> <-> T*; game/UnkTUInit.h
// and src/game_5821e4/UnkStaticInit.h) and register it with fn_71000a16c4; at start-up fn_71000a497c adds each to
// the conversions of the type whose name key is `from` (CType::m_conversions, CType_AddConversion), under `to`. The
// conversion lookups (fn_710009d7a8, CType_AssignOrConvertValue, fn_710009da40) find it under the target type's
// name key, on the source type or an ancestor, and call `convert`.
#include "types.h"

namespace base::reflection {

struct TypeConverter {
    // Converts the source value into the destination, which already holds a value of the target type.
    using Function = void (*)(void* dst, const void* src);

    // The source and target types' name keys: the 64-bit key of the type's name (CType::sName), which the type
    // objects' view in the static initialisers (game/UnkTUInit.h, UnkReflTypeInfo) declares as a pointer.
    void* from;
    void* to;
    Function convert;
    // The converter registered before this one (the registry is a list, newest first).
    TypeConverter* next;
};

// Most converter functions (about 480, the hidden `fn_<addr>` beside each static initialiser) are still declared
// with no parameters, the placeholder form of a callee whose signature was unknown. The registration helpers take
// them in that form and store them through this, which only restates the type; it goes once each declaration
// carries the (dst, src) parameters above.
inline TypeConverter::Function FromUntypedDecl(void (*convert)()) {
    return reinterpret_cast<TypeConverter::Function>(convert);
}

}  // namespace base::reflection

// The head of the global list of converters: the one registered last (reached through the GOT).
extern base::reflection::TypeConverter* g_unk_7101d5bdc8;

// Registers a converter: links it to the current head, if there is one, and makes it the head
// (src/base/reflection/UnkReflConverter.cpp). Canonical declaration: include this header, never redeclare.
void fn_71000a16c4(base::reflection::TypeConverter* converter);

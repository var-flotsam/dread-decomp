#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkTUInit.h"
#include "types.h"

// A copy of an UnkValue (game/UnkTUInit.h): its type is set only when the type can copy.
// unk_static_init::UnkNamedValueTmp (src/game_s7/UnkStaticInitS7.h), ErasedValue (base/ErasedValueVector.h), with a
// move instead of the copy, and base::reflection::InlineValue (base/reflection/ReflectedAttributes.h) are other views.
struct UnkValueCopy {
    u64 storage;
    const base::reflection::CType* type;

    explicit UnkValueCopy(const UnkValue& from) {
        type = nullptr;
        const base::reflection::CType* t = reinterpret_cast<const base::reflection::CType*>(from.type);
        if (t->m_copyConstruct) {
            type = t;
            t->m_copyConstruct(this, &from);
        }
    }
    ~UnkValueCopy() {
        if (type) {
            type->m_destroy(this);
            type = nullptr;
        }
    }
};
static_assert(sizeof(UnkValueCopy) == 0x10, "UnkValueCopy layout");

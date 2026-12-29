#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CType.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"

// A reflected value that starts empty and takes a copy of an object.
struct UnkStoredReflValue : base::reflection::UnkReflValue {
    UnkStoredReflValue() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void Store(const base::reflection::CType* new_type, const void* object) {
        const base::reflection::CType* current = type;
        if (current && by_reference == 0 &&
            (current == new_type ? new_type->m_copyAssign != nullptr : fn_710009d52c(new_type, current))) {
            fn_71000a1cc8(this, new_type, object);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, new_type, object, false);
        }
    }
};

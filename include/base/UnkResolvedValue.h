#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResolvedPair.h"
#include "base/reflection.h"
#include "types.h"

struct UnkAssignedRecord_a1ba4;
struct UnkReflPath_ovb0106;

// A resolved value (0x30 bytes): the reflected value and what came with it.
struct UnkResolvedValue {
    base::reflection::UnkReflValue value;
    u64 field_0x18;
    UnkResolvedPair field_0x20;
    UnkResolvedValue() {
        value.data = nullptr;
        value.type = nullptr;
        value.alloc_flags = 2;
        value.by_reference = 1;
        field_0x18 = 0;
        field_0x20.a = 0;
        field_0x20.b = 0;
    }
    UnkResolvedValue& operator=(const UnkResolvedValue& o) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&value),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&o.value));
        field_0x18 = o.field_0x18;
        field_0x20 = o.field_0x20;
        return *this;
    }
    ~UnkResolvedValue() { fn_71000a1c60(&value); }
    explicit UnkResolvedValue(const base::reflection::UnkReflValue& v) {
        fn_71000a179c(&value, &v);
        field_0x18 = 0;
        field_0x20.a = 0;
        field_0x20.b = 0;
    }
};

// Resolves a path of arguments (src/base/reflection/reflection_Resolve_ovb0106.cpp).
UnkResolvedValue fn_7100ad7cc0(UnkReflPath_ovb0106* path);

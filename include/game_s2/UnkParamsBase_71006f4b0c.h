#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The parameter block's options: a value and whether it was given.
template <class T>
struct UnkParamsOption_71006f4b0c {
    T value;
    bool set;

    UnkParamsOption_71006f4b0c() : set(false) {}
    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkParamsVector3_71006f4b0c {
    f32 x;
    f32 y;
    f32 z;

    UnkParamsVector3_71006f4b0c() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkParamsVector3_71006f4b0c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkParamsFunction_71006f4b0c {
    void* field_0x0;
    void (*fn)();

    UnkParamsFunction_71006f4b0c() : field_0x0(nullptr), fn(nullptr) {}
    UnkParamsFunction_71006f4b0c(void* field_0x0_, void (*fn_)()) : field_0x0(field_0x0_), fn(fn_) {}
};

// The first 0x38 bytes of a parameter block given to fn_71006f4b0c.
struct UnkParamsBase_71006f4b0c {
    void** vtable;
    UnkParamsOption_71006f4b0c<UnkParamsVector3_71006f4b0c> field_0x8;
    UnkParamsOption_71006f4b0c<f32> field_0x18;
    UnkParamsFunction_71006f4b0c field_0x20;
    bool has_field_0x20;  // 0x30
    u32 field_0x34;

    explicit UnkParamsBase_71006f4b0c(void** vtable_) : vtable(vtable_), has_field_0x20(false) {}
    void SetField_0x20(const UnkParamsFunction_71006f4b0c& value) {
        field_0x20 = value;
        has_field_0x20 = true;
    }
};
static_assert(sizeof(UnkParamsBase_71006f4b0c) == 0x38, "UnkParamsBase_71006f4b0c layout");

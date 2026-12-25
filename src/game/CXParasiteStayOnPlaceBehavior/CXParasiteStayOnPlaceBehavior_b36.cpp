// Two identical copy assignments in the CXParasiteStayOnPlaceBehavior unit (as those of
// CXParasiteGoTransformBehavior_b36.cpp, without the member at +0x60): the three words at +0x8 are
// copied as a block, then the handle at +0x58, the word at +0x50 and the array at +0x28 are
// assigned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "types.h"

struct UnkStayOnPlaceParams {
    void** vtable;
    struct {
        u64 words[3];
    } field_0x8;
    u8 pad_0x20[0x8];
    ErasedValueVector field_0x28;
    u32 field_0x50;
    base::CountedRef field_0x58;

    UnkStayOnPlaceParams& operator=(const UnkStayOnPlaceParams& other) {
        if (this != &other) {
            const base::CountedRef* handle = &other.field_0x58;
            field_0x8 = other.field_0x8;
            fn_7100234f78(&field_0x58, handle);
            field_0x50 = other.field_0x50;
            fn_710023b29c(&field_0x28, &other.field_0x28);
        }
        return *this;
    }
};
static_assert(__builtin_offsetof(UnkStayOnPlaceParams, field_0x58) == 0x58, "placeholder layout");

UnkStayOnPlaceParams* fn_71007ce128(UnkStayOnPlaceParams* self, const UnkStayOnPlaceParams* other) {
    return &(*self = *other);
}
UnkStayOnPlaceParams* fn_71007ce184(UnkStayOnPlaceParams* self, const UnkStayOnPlaceParams* other) {
    return &(*self = *other);
}

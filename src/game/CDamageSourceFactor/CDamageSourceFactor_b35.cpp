// Two identical assignment operators in the CDamageSourceFactor unit: unless the source is the object
// itself, everything after the vtable (0x8-0x6c) is copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/CDamageSourceFactor.h"
#include "types.h"

static inline CDamageSourceFactor* AssignFactor(CDamageSourceFactor* self, const CDamageSourceFactor* other) {
    if (self != other)
        *self = *other;
    return self;
}

// Declared as the reflection traits (src/reflection/CDamageSourceFactor.cpp) declare them.
void* fn_71008c307c(void* dst, const void* src) {
    return AssignFactor(static_cast<CDamageSourceFactor*>(dst), static_cast<const CDamageSourceFactor*>(src));
}
void* fn_71008c30c8(void* dst, const void* src) {
    return AssignFactor(static_cast<CDamageSourceFactor*>(dst), static_cast<const CDamageSourceFactor*>(src));
}

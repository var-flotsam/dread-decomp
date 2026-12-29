// Two identical assignment operators in the CRodomithonXSuckAttack unit: unless the source is the object
// itself, everything after the vtable (0x8-0x3c) is copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRodomithonXSuckAttack.h"
#include "types.h"

static inline UnkRodomithonXSuckAttack* AssignParams(
    UnkRodomithonXSuckAttack* self, const UnkRodomithonXSuckAttack* other) {
    if (self != other) {
        static_cast<CAttack&>(*self) = *other;
        self->field_0x28 = other->field_0x28;
    }
    return self;
}

// Declared as the reflection traits (src/reflection/CRodomithonXSuckAttack.cpp) declare them.
void* fn_7100664d7c(void* dst, const void* src) {
    return AssignParams(static_cast<UnkRodomithonXSuckAttack*>(dst), static_cast<const UnkRodomithonXSuckAttack*>(src));
}
void* fn_7100664da8(void* dst, const void* src) {
    return AssignParams(static_cast<UnkRodomithonXSuckAttack*>(dst), static_cast<const UnkRodomithonXSuckAttack*>(src));
}

// Unit 2704: moves an iterator's current value (a u32 index and a reflected value, held or referred to) into
// an empty one, which then holds it. The reflected value is moved out of line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkIterReflValue_l12f368 {
    struct Value {
        u32 index;
        alignas(8) u8 element[0x18];  // an UnkReflValue, 0x8
    };
    struct Ref {
        const u32* index;
        const UnkReflValue* element;
    };
    union {
        Value value;
        Ref ref;
    };
    u32 state;  // 0x20: 0 empty, 1 holds `value`, 2 refers through `ref`
};
static_assert(sizeof(UnkIterReflValue_l12f368) == 0x28, "layout");

// CLEANUP(steering): barrier: keeps the step to the held value apart from the store of the index before it
void fn_710112f368(void* dst, const void* src) {
    UnkIterReflValue_l12f368* self = static_cast<UnkIterReflValue_l12f368*>(dst);
    const UnkIterReflValue_l12f368* other = static_cast<const UnkIterReflValue_l12f368*>(src);
    self->state = 0;
    const UnkReflValue* element;
    switch (other->state) {
    case 1:
        self->state = 1;
        self->value.index = other->value.index;
        element = reinterpret_cast<const UnkReflValue*>(other->value.element);
        break;
    case 2: {
        self->state = 1;
        const UnkIterReflValue_l12f368::Ref ref = other->ref;
        self->value.index = *ref.index;
        element = ref.element;
        break;
    }
    default:
        return;
    }
    // Keeps the address of the held value from folding into the index store as a post-increment.
    asm("" : "+r"(self));
    fn_71000a179c(reinterpret_cast<UnkReflValue*>(self->value.element), element);
}

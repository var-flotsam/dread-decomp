// game::logic::collision::CCollider unit: copy constructor of a growable array of reference-counted
// pointers (base::global::CRntVector's layout): takes the source's settings, reserves its capacity
// and appends a counted copy of each element, growing like PushBack (including its hang).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

template <class Tag>
struct UnkSlotArray {
    UnkRefPtr* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkTag_71007ed25c;
void fn_71007ed25c(UnkSlotArray<UnkTag_71007ed25c>* self, u32 capacity);

void fn_7100d40548(UnkSlotArray<UnkTag_71007ed25c>* self, const UnkSlotArray<UnkTag_71007ed25c>& other) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other.step;
    self->field_0x14 = other.field_0x14;
    self->flags = other.flags;
    self->allocator = other.allocator;
    fn_71007ed25c(self, other.capacity);
    for (const UnkRefPtr *it = other.data, *end = it + other.count; it != end; ++it) {
        u32 n = self->count;
        u32 new_capacity = self->capacity;
        if (new_capacity <= n && self->step != 0)
            new_capacity = (n / self->step + 1) * self->step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_71007ed25c(self, new_capacity);
        // A null element is left as the new slot's null.
        UnkRefPtr* slot = new (&self->data[self->count]) UnkRefPtr();
        if (it->ptr)
            *slot = *it;
        ++self->count;
    }
}

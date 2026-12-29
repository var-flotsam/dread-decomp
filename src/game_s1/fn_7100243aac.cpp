// Frees an array of owned objects (base::global::CRntVector's layout, as UnkOwnedList in
// include/game_s2/UnkOwnedList.h): each element is taken out, shut down through its slot 0x90
// and deleted through its slot 0x10, then the array is freed. fn_71002de984 is a relative.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "game/UnkOwnedObject_l243c24.h"
#include "types.h"

struct UnkOwnedPtr_7100243aac {
    UnkOwnedObject_l243c24* ptr;

    ~UnkOwnedPtr_7100243aac() {
        UnkOwnedObject_l243c24* old = ptr;
        ptr = nullptr;
        if (old) {
            old->vf_0x90();
            old->vf_0x10();
        }
    }
};

struct UnkOwnedArray_7100243aac {
    UnkOwnedPtr_7100243aac* data;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x10];
    base::IAllocator* allocator;
};

void fn_7100243aac(UnkOwnedArray_7100243aac* self) {
    if (self->data) {
        for (u32 i = 0; i < self->count; ++i)
            self->data[i].~UnkOwnedPtr_7100243aac();
        self->count = 0;
        self->allocator->Free(self->data);
        self->capacity = 0;
    }
}

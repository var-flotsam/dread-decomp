// Unit 2566 (CMinimapManager::CTunableMinimapManager): the copy constructor of the keyed array of 0x118-byte records
// by u32 key: takes the other's settings, reserves its count (fn_7100eae334), copies each record and then the keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "game/UnkRecord118_leae14c.h"
#include "game/UnkTU2566.h"
#include "types.h"

// As src/game/CMinimapManager/CTunableMinimapManager_Reserve118_b49.cpp defines it.
struct UnkKeyed118Array_b49;

namespace {

struct UnkRecordArray_leae14c {
    UnkRecord118_leae14c* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
};

}  // namespace

void fn_7100eae14c(void* dst, const void* src) {
    auto* self = static_cast<UnkRecordArray_leae14c*>(dst);
    auto* other = static_cast<const UnkRecordArray_leae14c*>(src);
    self->values = nullptr;
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100eae334(reinterpret_cast<UnkKeyed118Array_b49*>(self), other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->values[i]) UnkRecord118_leae14c(other->values[i]);
    memcpy(self->keys, other->keys, static_cast<u64>(other->count) * sizeof(u32));
    self->count = other->count;
}

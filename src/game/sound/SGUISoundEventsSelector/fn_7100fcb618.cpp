// sound::SGUISoundEventsSelector's unit (tools/tu_map.py unit 2625): the copy constructor of an array of
// (key, string id) events.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;

// A string id held by an event: copies take a reference, moves take the pointer and leave the
// pool's empty string (CStrId has no move constructor).
struct UnkSoundEventId_fcb618 {
    StringPoolEntry* data;

    UnkSoundEventId_fcb618(const UnkSoundEventId_fcb618& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkSoundEventId_fcb618(UnkSoundEventId_fcb618&& other) : data(other.data) { other.data = &g_string_pool->empty; }
    ~UnkSoundEventId_fcb618() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkSoundEvent_fcb618 {
    u32 key;
    UnkSoundEventId_fcb618 id;
};
static_assert(sizeof(UnkSoundEvent_fcb618) == 0x10, "UnkSoundEvent_fcb618 layout");

using UnkSoundEventVector = base::global::CRntVector<UnkSoundEvent_fcb618>;

// The array's copy constructor: the source's settings and allocator, its capacity, then a copy of each
// event appended.
void fn_7100fcb618(UnkSoundEventVector* self, const UnkSoundEventVector* other) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->grow_on_access = other->grow_on_access;
    self->flags = other->flags;
    self->allocator = other->allocator;
    self->Reserve(other->capacity);
    if (other->count != 0) {
        const UnkSoundEvent_fcb618* end = other->data + other->count;
        for (const UnkSoundEvent_fcb618* p = other->data; p != end; ++p)
            self->PushBackCopy(*p);
    }
}

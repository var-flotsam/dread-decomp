// sound::SGUISoundEventsSelector's unit (tools/tu_map.py unit 2625): the copy-assignment of an array of
// (key, string id) events.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;

// A string id held by an event: CStrId with a move constructor. Copies take a reference, moves take
// the pointer and leave the pool's empty string.
struct UnkSoundEventId_fcb874 : base::global::StrIdBase {
    UnkSoundEventId_fcb874(const UnkSoundEventId_fcb874& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkSoundEventId_fcb874(UnkSoundEventId_fcb874&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkSoundEventId_fcb874() {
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

// What an event is selected by (a 32-bit value, copied whole).
struct UnkSoundEventKey {
    u32 value;
};

struct UnkSoundEvent_fcb874 {
    UnkSoundEventKey key;
    UnkSoundEventId_fcb874 id;
};
static_assert(sizeof(UnkSoundEvent_fcb874) == 0x10, "UnkSoundEvent_fcb874 layout");

using UnkSoundEventVector = base::global::CRntVector<UnkSoundEvent_fcb874>;

// The array's copy-assignment: drops this array's events, reserves the source's capacity and appends
// a copy of each of its events.
UnkSoundEventVector* fn_7100fcb874(UnkSoundEventVector* self, const UnkSoundEventVector* other) {
    if (self != other) {
        self->Clear();
        self->Reserve(other->capacity);
        if (other->count != 0) {
            const UnkSoundEvent_fcb874* end = other->data + other->count;
            for (const UnkSoundEvent_fcb874* p = other->data; p != end; ++p)
                self->PushBackCopy(*p);
        }
    }
    return self;
}

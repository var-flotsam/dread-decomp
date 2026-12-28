// GUI::CMissionLog's unit (tools/tu_map.py): the erase slot of the reflected collection type of the array of
// 0x38-byte mission-log records (a value, a string id and an array of ids): destroys the record the index
// iterator names and moves the later ones down by one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "types.h"

using base::global::StrIdBase;
using base::global::StringPool;

// A string id that can be moved from; its destructor releases in two steps, as CStrId::Reset does.
struct UnkMovableStrId_b5ba48 : StrIdBase {
    UnkMovableStrId_b5ba48(UnkMovableStrId_b5ba48&& other) : StrIdBase(other) {
        other.data = &g_string_pool->empty;
    }
    ~UnkMovableStrId_b5ba48() {
        if (StringPool* pool = g_string_pool) {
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

// An array of ids (CRntVector's layout) that takes the other's storage when moved and frees its own.
struct UnkStrIdArray_b5ba48 {
    UnkMovableStrId_b5ba48* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkStrIdArray_b5ba48(UnkStrIdArray_b5ba48&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          field_0x14(other.field_0x14), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkStrIdArray_b5ba48() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~UnkMovableStrId_b5ba48();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkMissionLogRecord_b5ba48 {
    u32 field_0x0;
    UnkMovableStrId_b5ba48 id;
    UnkStrIdArray_b5ba48 ids;
};
static_assert(sizeof(UnkMissionLogRecord_b5ba48) == sizeof(UnkElem38), "record size");

using UnkMissionLogRecords_b5ba48 = UnkElemArray<UnkMissionLogRecord_b5ba48>;

// Destroys the record at `index` and moves the later ones down by one.
static inline void EraseAt_b5ba48(UnkMissionLogRecords_b5ba48* self, u32 index) {
    if (index < self->count) {
        self->data[index].~UnkMissionLogRecord_b5ba48();
        for (u64 i = index; i < self->count - 1; ++i) {
            UnkMissionLogRecord_b5ba48* at = &self->data[i];
            new (at) UnkMissionLogRecord_b5ba48(static_cast<UnkMissionLogRecord_b5ba48&&>(at[1]));
            (&self->data[i])[1].~UnkMissionLogRecord_b5ba48();
        }
        self->count = self->count - 1;
    }
}

// The index goes through a 64-bit byte offset from the array and a pointer difference, which keeps the
// original's unfolded exact division.
void fn_7100b5ba48(UnkElem38Array* self, const u32* it) {
    UnkMissionLogRecord_b5ba48* base = reinterpret_cast<UnkMissionLogRecord_b5ba48*>(self);
    u64 offset = (u64)*it * sizeof(UnkMissionLogRecord_b5ba48);
    UnkMissionLogRecord_b5ba48* p =
        reinterpret_cast<UnkMissionLogRecord_b5ba48*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_b5ba48(reinterpret_cast<UnkMissionLogRecords_b5ba48*>(self), (u32)(p - base));
}

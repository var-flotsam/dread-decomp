// CSubAreaManager's unit (tools/tu_map.py unit 2577): pops the last entry of a ring of 64 16-byte entries
// (storage at +0x20, end pointer at +0x10, count at +0x18) and returns it: the entry's string id is moved
// out (the slot keeps the empty id), its three bytes at +0x8 are copied, then the slot's id is released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkReqQueue_b189.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkSubAreaExtra_b49a6 {
    u16 field_0x0;
    u8 field_0x2;
};

struct UnkSubAreaEntry_b49a6 {
    StringPoolEntry* id;
    UnkSubAreaExtra_b49a6 extra;  // 0x8

    ~UnkSubAreaEntry_b49a6();  // not reached here: the result is built in place

    // The id's two-step release (as base::global::CStrId::Reset).
    void ResetId() {
        if (StringPool* pool = g_string_pool) {
            if (id && id != &pool->empty) {
                --id->ref_count;
                if (id->ref_count == 0) {
                    StringPool_Release(pool, id);
                    pool = g_string_pool;
                }
            }
            id = &pool->empty;
        }
    }

    UnkSubAreaEntry_b49a6(UnkSubAreaEntry_b49a6&& other) {
        id = other.id;
        StringPoolEntry* empty = &g_string_pool->empty;
        other.id = empty;
        __builtin_memcpy(&extra, &other.extra, 3);
    }
};

static inline UnkSubAreaEntry_b49a6& Last(UnkReqQueue_b189* self) {
    return reinterpret_cast<UnkSubAreaEntry_b49a6&>(self->write == self->storage ? self->storage[63]
                                                                                 : self->write[-1]);
}

static inline void PopBack(UnkReqQueue_b189* self) {
    UnkSubAreaEntry_b49a6* last = &Last(self);
    last->ResetId();
    self->write = reinterpret_cast<UnkElement_7100eea334*>(last);
    --self->count;
}

UnkSubAreaEntry_b49a6 CSubAreaManager_PopBackRingEntry(UnkReqQueue_b189* self) {
    UnkSubAreaEntry_b49a6 r(static_cast<UnkSubAreaEntry_b49a6&&>(Last(self)));
    PopBack(self);
    return r;
}

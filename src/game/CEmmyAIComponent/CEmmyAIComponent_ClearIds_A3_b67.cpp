// CEmmyAIComponent's unit (tools/tu_map.py unit 811): resets every string id of the list at +0x2a5a8
// (count, then the ids from +0x2a5ac) to the empty string, releasing the old ones, and empties the list;
// with `refresh`, also resets the object at +0x2a300 (fn_71002b2638) and passes it on
// (fn_710110f8ac).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkEmmyAI_l554f18.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

void fn_71002b2638(void* object);

static inline void ResetId_A3_b67(StringPoolEntry*& data) {
    StringPool* pool = g_string_pool;
    if (pool) {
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

void fn_71005553a8(char* self, bool refresh) {
    UnkEmmyAI_l554f18* ai = reinterpret_cast<UnkEmmyAI_l554f18*>(self);
    for (u64 i = 0; i < ai->names.count; ++i)
        ResetId_A3_b67(ai->names.begin()[i].data);
    ai->names.count = 0;
    if (refresh) {
        void* object = ai->cellKeys;
        fn_71002b2638(object);
        fn_710110f8ac(self, object);
    }
}

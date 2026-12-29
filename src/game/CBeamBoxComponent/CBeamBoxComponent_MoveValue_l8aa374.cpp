// CBeamBoxComponent's unit (tools/tu_map.py unit 1355): moves the (index, entry) pair an iterator value holds
// or refers to into another, for an array of callback sets each with a string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "game/UnkMovedCallbackEntry.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;

// A string id whose move releases the old string, then takes the other's and leaves it the empty
// string of the pool it last loaded.
struct UnkMovedStrId_l8aa374 : CStrId {
    void Take(UnkMovedStrId_l8aa374& other) {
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
        data = other.data;
        other.data = &pool->empty;
    }
};

struct UnkEntry_l8aa374 {
    UnkMovedCallbackSet set;
    UnkMovedStrId_l8aa374 id;
};

using UnkEntryValue_l8aa374 = base::UnkIterValue<UnkEntry_l8aa374, u32>;

UnkEntryValue_l8aa374* fn_71008aa374(UnkEntryValue_l8aa374* self, UnkEntryValue_l8aa374* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        UnkEntry_l8aa374& src = other->value.element;
        UnkEntry_l8aa374& dst = self->Element();
        dst.set = static_cast<UnkMovedCallbackSet&&>(src.set);
        dst.id.Take(src.id);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        UnkEntry_l8aa374& src = *other->ref.element;
        UnkEntry_l8aa374& dst = self->Element();
        dst.set = static_cast<UnkMovedCallbackSet&&>(src.set);
        dst.id.Take(src.id);
    }
    return self;
}

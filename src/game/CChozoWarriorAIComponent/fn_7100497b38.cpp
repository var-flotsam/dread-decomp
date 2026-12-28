// CChozoWarriorAIComponent unit (tools/tu_map.py): constructor of a record of three string ids from a list
// of up to three: all three start empty (creating the pool first when there is none), then each listed id
// is copied in order; a longer list leaves them empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

struct UnkStrIds3_l497b38 {
    CStrId ids[3];
};

// An empty string id: the default constructor, inlined.
static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100497b38(void* self, const StrIdBase* ids, u64 count) {
    UnkStrIds3_l497b38* record = static_cast<UnkStrIds3_l497b38*>(self);
    InitEmptyStrId(&record->ids[0]);
    InitEmptyStrId(&record->ids[1]);
    InitEmptyStrId(&record->ids[2]);
    // The count is taken as 32 bits and checked against the record's capacity.
    if ((u32)count <= sizeof(record->ids) / sizeof(record->ids[0])) {
        const CStrId* list = static_cast<const CStrId*>(ids);
        u32 n = 0;
        for (const CStrId* it = list; it != list + count; ++it) {
            CStrId id = *it;
            record->ids[n++] = id;
        }
    }
}

// UnkTU2604: move-assignment of a string id followed by five values: destroys the old id, then moves the
// other's over (the other is left with the empty id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "types.h"

using namespace base::global;

// A string id moved by taking its pointer, whose destructor decrements and tests in two steps
// (base/global/UnkTwoStepStrId.h's UnkMovedStrId has no destructor).
struct UnkMoveOnlyStrId {
    StringPoolEntry* data;

    UnkMoveOnlyStrId(UnkMoveOnlyStrId&& other) {
        StringPoolEntry* d = other.data;
        data = d;
        other.data = &g_string_pool->empty;
    }
    ~UnkMoveOnlyStrId() {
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

struct UnkIdFiveValues {
    UnkMoveOnlyStrId id;
    struct Values {
        u32 v[5];
    };

    Values values;

    UnkIdFiveValues(UnkIdFiveValues&& other) : id(static_cast<UnkMoveOnlyStrId&&>(other.id)), values(other.values) {}
};

UnkIdFiveValues* fn_7100f90c50(UnkIdFiveValues* self, UnkIdFiveValues* other) {
    if (self != other) {
        self->~UnkIdFiveValues();
        new (self) UnkIdFiveValues(static_cast<UnkIdFiveValues&&>(*other));
    }
    return self;
}

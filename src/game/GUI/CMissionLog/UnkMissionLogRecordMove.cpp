// In GUI::CMissionLog's unit: the move-assignment of a value, a string id and an array of ids,
// as fn_7100e077d0 (src/game/logic/collision/CCollider/fn_7100d3d424.cpp) but checking for
// self-assignment only before the array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CStrId.h"
#include "types.h"

using namespace base::global;

// A string id whose destructor decrements and tests in two steps.
struct UnkMissionLogStrId {
    StringPoolEntry* data;

    ~UnkMissionLogStrId() {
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

    // Releases the old id, then takes the other's (leaving it empty).
    void MoveAssign(UnkMissionLogStrId* other) {
        this->~UnkMissionLogStrId();
        data = other->data;
        other->data = &g_string_pool->empty;
    }
};

struct UnkMissionLogRecord {
    u32 field_0x0;
    UnkMissionLogStrId id;
    UnkMovedArray<UnkMissionLogStrId> ids;
};

UnkMissionLogRecord* fn_7100b5b31c(UnkMissionLogRecord* self, UnkMissionLogRecord* other) {
    self->field_0x0 = other->field_0x0;
    self->id.MoveAssign(&other->id);
    if (self != other)
        self->ids.MoveFrom(&other->ids);
    return self;
}

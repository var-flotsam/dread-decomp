// Copy constructor of a pair of path-id lists: each list copies its settings, reserves the
// source's capacity and appends a copy of every id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResPathVec.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkTU2647.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkPathIdList_710103a240 : base::global::CRntVector<CFilePathStrId> {
    void Reserve(u32 capacity) { fn_7100018450(reinterpret_cast<UnkResPathVec*>(this), capacity); }

    void Append(const CFilePathStrId& id) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        // Copied bitwise, then the reference taken: count is reloaded after the store.
        CFilePathStrId* slot = &data[count];
        base::global::StringPoolEntry* value = id.data;
        __builtin_memcpy(slot, &value, sizeof(value));
        if (&g_file_path_pool->empty != value)
            ++value->ref_count;
        ++count;
    }

    void CopyFrom(const UnkPathIdList_710103a240& other) {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = other.step;
        grow_on_access = other.grow_on_access;
        flags = other.flags;
        allocator = other.allocator;
        Reserve(other.capacity);
        for (const CFilePathStrId *it = other.data, *end = it + other.count; it != end; ++it)
            Append(*it);
    }
};

struct UnkPathIdListPair_710103a240 {
    UnkPathIdList_710103a240 first;
    UnkPathIdList_710103a240 second;
};

void fn_710103a240(UnkPathIdListPair_710103a240* self, const UnkPathIdListPair_710103a240* other) {
    self->first.CopyFrom(other->first);
    self->second.CopyFrom(other->second);
}

// CSwarmControllerComponent unit: counts down the delayed releases of the swarm controller; each one
// whose time has run out releases every entry of its group (fn_7100d35a98) and is erased.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "game/UnkBroadphaseObject.h"
#include "types.h"

struct UnkClone_fn_710074e5ac;
typedef base::UnkCloneSubVec<UnkClone_fn_710074e5ac> UnkEntryList;
typedef base::global::CRntVector<UnkEntryList> UnkEntryLists;

extern template void base::refl_ResizeSubVecs(UnkEntryLists*, u32);

struct UnkSwarmController_ovb6;

struct UnkPendingRelease {
    u32 group;
    f32 time;
};

struct UnkPendingReleases {
    UnkPendingRelease* data;
    u32 count;

    // `entries` is `data` as the caller read it; it is read again after each move, as the count is.
    void EraseAt(UnkPendingRelease* entries, u32 index) {
        if (index >= count)
            return;
        u64 i = index;
        bool more = i < count - 1;
        while (more) {
            UnkPendingRelease* entry = &entries[i];
            ++i;
            *entry = entry[1];
            more = i < count - 1;
            entries = data;
        }
        count = count - 1;
    }
};

struct UnkSwarmReleases {
    u8 pad_0x0[0x140];
    UnkEntryLists groups;  // 0x140
    UnkPendingReleases pending;  // 0x168
};
static_assert(__builtin_offsetof(UnkSwarmReleases, pending) == 0x168, "UnkSwarmReleases layout");

static inline UnkEntryList& GroupAt(UnkEntryLists* lists, u32 index) {
    if (lists->grow_on_access && lists->count <= index) {
        if (lists->capacity <= index && lists->step != 0) {
            u32 grown = (index / lists->step + 1) * lists->step;
            if (lists->capacity < grown) {
                UnkEntryList* p = static_cast<UnkEntryList*>(
                    lists->allocator->Allocate((u64)grown * sizeof(UnkEntryList), 8, lists->flags));
                if (UnkEntryList* src = lists->data) {
                    UnkEntryList* dst = p;
                    for (u32 i = 0; i < lists->count; ++i, ++dst, ++src) {
                        dst->data = src->data;
                        dst->count = src->count;
                        dst->capacity = src->capacity;
                        dst->step = src->step;
                        dst->field_0x14 = src->field_0x14;
                        dst->flags = src->flags;
                        dst->allocator = src->allocator;
                        src->data = nullptr;
                        src->count = 0;
                        src->capacity = 0;
                    }
                    lists->allocator->Free(lists->data);
                }
                lists->data = p;
                lists->capacity = grown;
            }
        }
        base::refl_ResizeSubVecs(lists, index + 1);
    }
    return lists->data[index];
}

void fn_710074a360(UnkSwarmController_ovb6* controller, f32 dt) {
    UnkSwarmReleases* self = reinterpret_cast<UnkSwarmReleases*>(controller);
    UnkPendingRelease* it = self->pending.data;
    while (self->pending.data + self->pending.count != it) {
        if (it->time < dt) {
            UnkEntryList& list = GroupAt(&self->groups, it->group);
            UnkEntry** entries = static_cast<UnkEntry**>(list.data);
            UnkEntry** end = entries + list.count;
            for (UnkEntry** p = entries; p != end; ++p)
                fn_7100d35a98(*p, false);
            u32 pos = it - self->pending.data;
            self->pending.EraseAt(self->pending.data, pos);
            it = self->pending.data + pos;
        } else {
            it->time -= dt;
            ++it;
        }
    }
}

// CTimelineComponent unit: plays an action on the component's track for the action's class, making the
// track from the unit's pool (and adding it to the table) the first time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>
#include <memory>
#include <new>
#include <utility>

#include "base/UnkBlockArrayPool.h"
#include "base/global/CRntVector.h"
#include "base/global/timeline/TLayers.h"
#include "game/CTimelineComponent.h"
#include "game/UnkBoundFunction.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1730.h"
#include "game/operator_new.h"
#include "types.h"

struct UnkTimelineTrack_ovb0089;

// This unit calls its own copy of libc++'s std::__throw_bad_function_call, which CTimelineComponent_Erase_la2d054.cpp
// defines.
namespace unit1542 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100a2e300");
}  // namespace unit1542
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
namespace __function {
template <>
inline void __value_func<void(UnkTimelineTrack_ovb0089*)>::operator()(UnkTimelineTrack_ovb0089*&& track) const {
    if (!__f_)
        unit1542::__throw_bad_function_call();
    (*__f_)(static_cast<UnkTimelineTrack_ovb0089*&&>(track));
}
}  // namespace __function
}  // namespace __1
}  // namespace std
#endif

using UnkTimelineTrackPtr_ovb0089 =
    std::unique_ptr<UnkTimelineTrack_ovb0089, std::function<void(UnkTimelineTrack_ovb0089*)>>;

struct UnkTimelineTrackTable_ovb0089 {
    UnkTimelineTrackPtr_ovb0089* values;
    u64* keys;
    u32 count;
    u32 capacity;
    u32 field_0x18;
    u32 flags;
    base::IAllocator* allocator;

    void DestroyAll() {
        if (values && count) {
            u64 i = 0;
            do {
                values[i].~UnkTimelineTrackPtr_ovb0089();
            } while (++i < count);
        }
    }
};

void fn_7100a2d678(UnkTimelineTrackTable_ovb0089* self, u32 n);

// A request's mode (passed by value, through memory).
struct UnkFlags_7101176ea8 {
    u32 value;
    UnkFlags_7101176ea8(u32 v) : value(v) {}
    UnkFlags_7101176ea8(const UnkFlags_7101176ea8& o) : value(o.value) {}
    UnkFlags_7101176ea8& operator=(const UnkFlags_7101176ea8& o) {
        value = o.value;
        return *this;
    }
};

// What fn_710070dffc is given: the action, its mode, a blend time, a start, a variant index and a mask.
struct UnkAnimRequest {
    void* action;
    UnkFlags_7101176ea8 flags;
    ActionBlendTime time;
    AnimTimeRef start;
    s32 idx;
    UnkFlags_7101176ea8 layers;

    UnkAnimRequest()
        : action(nullptr), flags(0), time(g_action_blend_time_zero), start(g_anim_time_ref_start), idx(-1),
          layers(base::global::timeline::AllLayers().bits) {}
    UnkAnimRequest(void* a, UnkFlags_7101176ea8 f)
        : action(a), flags(f), time(g_action_blend_time_zero), start(g_anim_time_ref_start), idx(-1),
          layers(base::global::timeline::AllLayers().bits) {}
};

bool fn_710070dffc(UnkTrack* track, UnkAnimRequest* request);
void fn_710070d7f0(UnkBoneFilter_ovb0138* self, void* skeleton);
void fn_710070d7e0(UnkBoneFilter_ovb0138* self, void* field);

extern UnkBlockArrayPool g_unk_7172746f00;

struct UnkActionClass_la2c200 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkAction_la2c200 {
    u8 pad_0x0[0x38];
    UnkActionClass_la2c200* cls;  // 0x38
};

struct UnkTimelineComponent_la2c200 {
    u8 pad_0x0[0x30];
    void* skeleton;  // 0x30
    u8 pad_0x38[0x8];
    u8 field_0x40[0x28];
    UnkTimelineTrackTable_ovb0089 tracks;  // 0x68
};
static_assert(__builtin_offsetof(UnkTimelineComponent_la2c200, tracks) == 0x68, "layout");

static inline UnkBoneFilter_ovb0138* Filter_la2c200(UnkTimelineTrack_ovb0089* track) {
    return reinterpret_cast<UnkBoneFilter_ovb0138*>(track);
}

// The track under `key`, or the end of the table.
static inline UnkTimelineTrackPtr_ovb0089* FindTrack_la2c200(UnkTimelineTrackTable_ovb0089* table, const u64& key) {
    const u64* slot = table->keys;
    for (u64 i = 0; i < table->count; ++i, ++slot) {
        if (key == *slot)
            return &table->values[i];
    }
    return &table->values[table->count];
}

// Adds `track` under `key` and returns where it went.
static inline UnkTimelineTrackPtr_ovb0089* AddTrack_la2c200(UnkTimelineTrackTable_ovb0089* table, u64 key,
                                                   UnkTimelineTrackPtr_ovb0089&& track) {
    if (table->count == table->capacity)
        fn_7100a2d678(table, table->count + table->field_0x18);
    table->keys[table->count] = key;
    new (&table->values[table->count]) UnkTimelineTrackPtr_ovb0089(std::move(track));
    u32 n = ++table->count;
    UnkTimelineTrackPtr_ovb0089* last = &table->values[n];
    return n ? last - 1 : table->values;
}

// Gives a track back to the pool it came from.
struct UnkTimelineTrackRelease_la2c200 {
    UnkBlockArrayPool* pool;
};
extern char g_unk_7101a8deb8[];  // the vtable of its callable

// A new track from the unit's pool, returned to the pool when dropped.
static inline UnkTimelineTrackPtr_ovb0089 MakeTrack_la2c200() {
    UnkBlockArrayPool* pool = &g_unk_7172746f00;
    UnkTimelineTrack_ovb0089* track = nullptr;
    if (pool->count) {
        pool->count--;
        track = static_cast<UnkTimelineTrack_ovb0089*>(
            BlockFreeList_Pop(reinterpret_cast<UnkVoicePool_b56*>(&pool->list)));
    }
    fn_710070d188(Filter_la2c200(track));
    UnkTimelineTrackPtr_ovb0089 made;
    made.reset(track);
    new (&made.get_deleter()) UnkFunctionMembers<g_unk_7101a8deb8, UnkTimelineTrackRelease_la2c200>({pool});
    return made;
}

void fn_7100a2c200(UnkTimelineComponent* component, void* entry, __attribute__((noescape)) const u32* value) {
    auto* self = reinterpret_cast<UnkTimelineComponent_la2c200*>(component);
    auto* action = static_cast<UnkAction_la2c200*>(entry);
    if (!action)
        return;
    UnkTimelineTrackTable_ovb0089* table = &self->tracks;
    UnkTimelineTrackPtr_ovb0089* it = FindTrack_la2c200(table, action->cls->hash);
    if (it == &table->values[table->count]) {
        UnkTimelineTrackPtr_ovb0089 track = MakeTrack_la2c200();
        if (track) {
            fn_710070d7f0(Filter_la2c200(track.get()), self->skeleton);
            fn_710070d7e0(Filter_la2c200(track.get()), self->field_0x40);
            it = AddTrack_la2c200(table, action->cls->hash, std::move(track));
        }
    }
    if (it == &table->values[table->count])
        return;
    UnkAnimRequest request(action, 2);
    request.layers = *value;
    fn_710070dffc(reinterpret_cast<UnkTrack*>(it->get()), &request);
}

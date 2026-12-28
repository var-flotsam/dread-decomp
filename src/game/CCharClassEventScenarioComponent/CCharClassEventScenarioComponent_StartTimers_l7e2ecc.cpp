// CCharClassEventScenarioComponent unit (tools/tu_map.py unit 1251): starts the scenario's timers in a
// mode. For each linked actor whose timer is not already in that mode (unless forced), it looks up the
// actor's animation for the mode in the entry's id lists (grown on demand) and gives the timer a random
// phase within that animation's length and a random delay.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkTU67.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntVector;
using base::global::StringPoolEntry;

extern "C" int rand();
extern "C" float fmodf(float x, float y);

struct UnkScenarioIdList_ovb0097;

// Up to four animation ids, one for each mode.
struct __attribute__((packed)) UnkScenarioIdList_l7e2ecc {
    u32 count;
    StringPoolEntry* ids[4];  // 0x4, string ids

    UnkScenarioIdList_l7e2ecc() { count = 0; }
    UnkScenarioIdList_l7e2ecc(const UnkScenarioIdList_l7e2ecc& other) {
        for (u64 i = 0; i < other.count; ++i) {
            StringPoolEntry* id = other.ids[i];
            ids[i] = id;
            if (&g_string_pool->empty != id)
                ++id->ref_count;
        }
        count = other.count;
    }
    ~UnkScenarioIdList_l7e2ecc() { SetCount(0); }

    void SetCount(u32 n) { fn_71007e572c(reinterpret_cast<UnkScenarioIdList_ovb0097*>(this), n); }
};
static_assert(sizeof(UnkScenarioIdList_l7e2ecc) == 0x24, "UnkScenarioIdList_l7e2ecc layout");

using UnkScenarioIds_l7e2ecc = base::global::CRntVector<UnkScenarioIdList_l7e2ecc>;

struct UnkScenarioTimer_ovb0097;
struct UnkGroups_l7e1730;

// A timer of the scenario (0x18 bytes).
struct UnkScenarioTimer_l7e2ecc {
    u64 key;    // the animation's id
    f32 time;   // 0x8, -1 when stopped
    f32 phase;  // 0xc
    u32 mode;   // 0x10
    bool forced;  // 0x14
};

struct UnkScenarioTarget_l7e2ecc : base::RefCounted {
    void* field_0x10;
};

// A linked actor: the property it is read from, resolved once into the handle.
struct UnkScenarioLink_l7e2ecc {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    base::CountedRef handle;  // 0x38
};

struct UnkScenarioAnim_l7e2ecc {
    u8 pad_0x0[0x24];
    s32 length;  // 0x24
};

struct UnkEventScenario_l7e2ecc {
    u8 pad_0x0[0x108];
    base::global::CRntVector<void*> links;                  // 0x108
    base::global::CRntVector<UnkScenarioIds_l7e2ecc> entries;  // 0x130
    base::global::CRntVector<u32> randoms;                  // 0x158
    base::global::CRntVector<void*> timers;                 // 0x180
    base::global::CRntVector<u32> modes;                    // 0x1a8
};
static_assert(__builtin_offsetof(UnkEventScenario_l7e2ecc, modes) == 0x1a8, "layout");

static inline f32 Random01_l7e2ecc() {
    return (rand() & 0x7fff) * (1.0 / 32767.0);
}

static inline f32 RandomRange_l7e2ecc(f32 lo, f32 hi) {
    return Random01_l7e2ecc() * (hi - lo) + lo;
}

// Grows the entries to index + 1 when the vector grows on demand: the capacity first to the next
// multiple of the step, then the count.
static inline void GrowEntries_l7e2ecc(base::global::CRntVector<UnkScenarioIds_l7e2ecc>* entries, u64 index) {
    if (entries->grow_on_access && index >= entries->count) {
        if (index >= entries->capacity && entries->step != 0) {
            u32 grown = ((u32)index / entries->step + 1) * entries->step;
            if (entries->capacity < grown) {
                auto* p = static_cast<UnkScenarioIds_l7e2ecc*>(
                    entries->allocator->Allocate((u64)grown * sizeof(UnkScenarioIds_l7e2ecc), 8, entries->flags));
                if (entries->data) {
                    UnkScenarioIds_l7e2ecc* src = entries->data;
                    UnkScenarioIds_l7e2ecc* dst = p;
                    for (u32 i = 0; i < entries->count; ++i, ++dst, ++src)
                        new (dst) UnkScenarioIds_l7e2ecc(static_cast<UnkScenarioIds_l7e2ecc&&>(*src));
                    entries->allocator->Free(entries->data);
                }
                entries->data = p;
                entries->capacity = grown;
            }
        }
        fn_71007e58a0(reinterpret_cast<base::global::CRntVector<UnkGroups_l7e1730>*>(entries), (u32)index + 1);
    }
}

// Moves the lists into a new array of n and frees the old one. One function, where CRntVector's
// Reallocate gets the array from MoveTo: the two are compiled differently.
inline void ReallocateLists_l7e2ecc(UnkScenarioIds_l7e2ecc* entry, u32 n) {
    auto* p = static_cast<UnkScenarioIdList_l7e2ecc*>(
        entry->allocator->Allocate((u64)n * sizeof(UnkScenarioIdList_l7e2ecc), 8, entry->flags));
    if (entry->data) {
        UnkScenarioIdList_l7e2ecc* src = entry->data;
        UnkScenarioIdList_l7e2ecc* dst = p;
        for (u32 i = 0; i < entry->count; ++i, ++dst, ++src) {
            new (dst) UnkScenarioIdList_l7e2ecc(*src);
            src->~UnkScenarioIdList_l7e2ecc();
        }
        entry->allocator->Free(entry->data);
    }
    entry->data = p;
    entry->capacity = n;
}

// CRntVector's GrowAt over that: the list at `index`, growing the array to it when it grows on access.
inline UnkScenarioIdList_l7e2ecc& ListAt_l7e2ecc(UnkScenarioIds_l7e2ecc* entry, u32 index) {
    if (entry->grow_on_access && entry->count <= index) {
        u32 cap = entry->capacity;
        if (cap <= index && entry->step != 0) {
            u32 grown = entry->GrownCapacity(index);
            if (cap < grown) {
                ReallocateLists_l7e2ecc(entry, grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            ReallocateLists_l7e2ecc(entry, n);
        for (u32 i = entry->count; i < n; ++i)
            new (&entry->data[i]) UnkScenarioIdList_l7e2ecc();
        entry->count = n;
    }
    return entry->data[index];
}

void fn_71007e2ecc(UnkEventScenario_b49a2* self_, u32 mode, bool force, f32 phase, f32 phase_range,
                   f32 time_min, f32 time_max) {
    auto* self = reinterpret_cast<UnkEventScenario_l7e2ecc*>(self_);
    for (u64 i = 0; i < self->links.count; ++i) {
        auto& timer = reinterpret_cast<UnkScenarioTimer_l7e2ecc&>(fn_71007e45dc(
            reinterpret_cast<base::global::CRntVector<UnkScenarioTimer_ovb0097>*>(&self->timers), i));
        if (*fn_71007e47d4(&self->modes, i) == mode && !force) {
            timer.time = -1.0f;
            continue;
        }

        auto* link = reinterpret_cast<UnkScenarioLink_l7e2ecc*>(
            fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(&self->links), i));
        if (link->state == 1) {
            {
                UnkRefPtr reference = fn_710023b580(link->source);
                fn_7100234f78(&link->handle, reinterpret_cast<const base::CountedRef*>(&reference));
            }
            link->state = 2;
        }
        auto* holder = static_cast<UnkScenarioTarget_l7e2ecc*>(link->handle.ptr);
        if (!holder || !holder->field_0x10)
            continue;
        UnkWeakTarget* target = fn_71007e4924(holder->field_0x10);
        if (!target)
            continue;

        GrowEntries_l7e2ecc(&self->entries, i);
        UnkScenarioIds_l7e2ecc& entry = self->entries.data[i];
        u32 index = *fn_710008c504(&self->randoms, i);
        UnkScenarioIdList_l7e2ecc& list = ListAt_l7e2ecc(&entry, index);
        if (mode + 1 > list.count)
            list.SetCount(mode + 1);
        timer.key = list.ids[mode]->Key();
        timer.mode = mode;
        timer.forced = force;
        timer.phase = RandomRange_l7e2ecc(0.0f, phase_range) + phase;
        auto* anim = static_cast<UnkScenarioAnim_l7e2ecc*>(fn_7101176d34(
            reinterpret_cast<UnkStruct_7101176ea8*>(target), reinterpret_cast<void*>(timer.key)));
        if (anim) {
            timer.phase = fmodf(timer.phase, (f32)anim->length);
            timer.time = RandomRange_l7e2ecc(time_min, time_max);
        } else {
            timer.time = -1.0f;
        }
    }
}

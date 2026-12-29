// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): fills `out` with the ids the manager keeps under the
// object's id (dropping the empty ones), then hands each live actor of the object's entries in the scenario's
// first layer to fn_7100360044.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU83.h"
#include "game_s2/WeakHandle.h"
#include "base/UnkAtExit.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkScenarioLayer_ovb0032;
struct UnkScenarioKey_ovb0032;

// A string id: moves take the id and leave the pool's empty string.
struct UnkId_leeb87c {
    StringPoolEntry* data;

    UnkId_leeb87c(UnkId_leeb87c&& other) : data(other.data) { other.data = &g_string_pool->empty; }
    ~UnkId_leeb87c() {
        if (base::global::StringPool* pool = g_string_pool) {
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

using UnkIds_leeb87c = base::global::CRntVector<UnkId_leeb87c>;

// The ids kept under one key.
struct UnkIdEntry_leeb87c {
    StringPoolEntry* key;
    UnkIds_leeb87c ids;  // 0x8
};

struct UnkSubAreaMgr_leeb87c {
    u8 pad_0x0[0x888];
    base::global::CRntVector<UnkIdEntry_leeb87c*> entries;  // 0x888

    // The ids kept under `id`, or null.
    const UnkIds_leeb87c* Find(StringPoolEntry* id) {
        for (UnkIdEntry_leeb87c **it = entries.data, **end = entries.data + entries.count; it != end; ++it) {
            if ((*it)->key == id)
                return &(*it)->ids;
        }
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leeb87c, entries) == 0x888, "layout");

// The object whose ids are gathered: the header's `key` names its first member.
struct UnkSceneObject_leeb87c {
    u8 pad_0x0[0x28];
    StringPoolEntry* id;  // 0x28
    u8 pad_0x30[0x20];
    UnkScenarioKey_ovb0032* key;  // 0x50
};

struct UnkWeakTarget_leeb87c {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

// An entry of the layer's list (0x40 bytes).
struct UnkLayerEntry_leeb87c {
    u8 pad_0x0[0x8];
    u8 member[0x28];          // 0x8, the property read for the actor
    u32 state;                // 0x30
    base::CountedRef handle;  // 0x38

    // The entry's actor, or null; its weak handle is read from the property first when it is still due.
    void* Actor() {
        if (state == 1) {
            fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(
                                       &static_cast<const UnkRefPtr&>(fn_710023b580(member))));
            state = 2;
        }
        auto* target = reinterpret_cast<const UnkWeakTarget_leeb87c*>(handle.ptr);
        return target ? target->object : nullptr;
    }
};
static_assert(sizeof(UnkLayerEntry_leeb87c) == 0x40, "layout");

// A forward iterator over the entries.
struct UnkLayerIter_leeb87c {
    UnkLayerEntry_leeb87c* entry;

    UnkLayerEntry_leeb87c& operator*() const { return *entry; }
    UnkLayerIter_leeb87c& operator++() {
        ++entry;
        return *this;
    }
    bool operator!=(const UnkLayerIter_leeb87c& other) const { return entry != other.entry; }
};

struct UnkLayerEntries_leeb87c {
    UnkLayerEntry_leeb87c* data;
    u32 count;

    UnkLayerIter_leeb87c begin() { return {data}; }
    UnkLayerIter_leeb87c end() { return {data + count}; }
};

// Moves the id after `index` down into its place.
static inline void MoveNextDown(UnkIds_leeb87c* ids, u64 index) {
    UnkId_leeb87c* at = &ids->data[index];
    new (at) UnkId_leeb87c(static_cast<UnkId_leeb87c&&>(at[1]));
    (&ids->data[index])[1].~UnkId_leeb87c();
}

// Destroys the id at `index` and moves the later ones down.
static inline void EraseAt(UnkIds_leeb87c* ids, u32 index) {
    if (index >= ids->count)
        return;
    ids->data[index].~UnkId_leeb87c();
    for (u64 i = index; i < ids->count - 1; ++i)
        MoveNextDown(ids, i);
    ids->count = ids->count - 1;
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

struct UnkIdElem;
void fn_71008600a8(base::global::CRntVector<UnkIdElem>* self);  // the id vector's destructor

// The empty id list in the unit's block, and its guard.
struct UnkEmptyIdStatics_leeb87c {
    u64 guard;
    u8 pad_0x8[0x38 - 0x8];
    UnkIds_leeb87c ids;  // 0x38
};
static_assert(__builtin_offsetof(UnkEmptyIdStatics_leeb87c, ids) == 0x38, "layout");
extern UnkEmptyIdStatics_leeb87c g_unk_71729daf20 __attribute__((visibility("hidden")));

void fn_7100eeb87c(CSubAreaManager* manager, const base::global::CStrId* key,
                   base::global::CRntVector<base::global::CStrId>* out) {
    auto* self = reinterpret_cast<UnkSubAreaMgr_leeb87c*>(manager);
    auto* object = reinterpret_cast<const UnkSceneObject_leeb87c*>(key);
    auto* ids = reinterpret_cast<UnkIds_leeb87c*>(out);
    ids->Clear();
    if (!object)
        return;

    if (object->id != &g_string_pool->empty) {
        const UnkIds_leeb87c* kept = self->Find(object->id);
        if (!kept) {
            UnkEmptyIdStatics_leeb87c& statics = g_unk_71729daf20;
            if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
                if (__cxa_guard_acquire(&statics.guard)) {
                    new (&statics.ids) UnkIds_leeb87c(0xf);
                    __cxa_atexit(reinterpret_cast<void (*)(void*)>(fn_71008600a8), &statics.ids, g_unk_7101a19000);
                    __cxa_guard_release(&statics.guard);
                }
            }
            kept = &statics.ids;
        }
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(ids), reinterpret_cast<const UnkStruct_0x28*>(kept));
        for (u32 i = ids->count; i != 0; --i) {
            if (ids->data[i - 1].data == &g_string_pool->empty)
                EraseAt(ids, i - 1);
        }
    }

    auto* entries = static_cast<UnkLayerEntries_leeb87c*>(
        fn_71011a3234(reinterpret_cast<UnkScenarioLayer_ovb0032*>(g_unk_7101d47310->field_0x608), 0, &object->key));
    if (!entries)
        return;
    for (UnkLayerEntry_leeb87c& entry : *entries) {
        if (entry.Actor())
            fn_7100360044(entry.Actor());
    }
}

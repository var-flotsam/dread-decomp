// Unit 2553 (CGameManager::CTunableGameManager's): unregisters an object from an id, removing the first
// entry of the id's list that leads to the same object as its weak handle (created on first use).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A counted reference to a weak handle, held during the search.
struct UnkHandleRef_lde9730 {
    WeakHandle* handle;

    explicit UnkHandleRef_lde9730(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_lde9730() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A slot of the list: a counted reference to a weak handle.
struct UnkHandleSlot_lde9730 {
    WeakHandle* handle;

    UnkHandleSlot_lde9730(const UnkHandleSlot_lde9730& other) {
        handle = nullptr;
        if (WeakHandle* p = other.handle) {
            ++p->ref_count;
            if (WeakHandle* old = handle) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            handle = p;
        }
    }
    ~UnkHandleSlot_lde9730() {
        if (WeakHandle* p = handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

using UnkHandleList_lde9730 = base::global::CRntVector<UnkHandleSlot_lde9730>;

// What a weak handle leads to (nothing for no handle).
static inline UnkWeakTarget* TargetOf(WeakHandle* handle) { return handle ? handle->target : nullptr; }

// The slot at `i` (nothing past the end).
static inline UnkHandleSlot_lde9730* SlotAt(UnkHandleList_lde9730* list, u32 i) {
    return i < list->count ? &list->data[i] : nullptr;
}

// Moves the slot after `index` down into its place.
static inline void MoveNextDown(UnkHandleList_lde9730* list, u64 index) {
    UnkHandleSlot_lde9730* at = &list->data[index];
    new (at) UnkHandleSlot_lde9730(at[1]);
    (&list->data[index])[1].~UnkHandleSlot_lde9730();
}

// Removes the slot at `index`, moving the later ones down.
static inline void EraseAt(UnkHandleList_lde9730* list, u32 index) {
    if (index >= list->count)
        return;
    list->data[index].~UnkHandleSlot_lde9730();
    for (u64 i = index; i < list->count - 1; ++i)
        MoveNextDown(list, i);
    list->count = list->count - 1;
}

void fn_7100de9730(UnkGameManager* manager, UnkSpawnGroupKey* key, void* object) {
    UnkGameManagerIdList* ids = manager->field_0x2450.Find(*reinterpret_cast<const u64*>(key));
    UnkHandleRef_lde9730 handle(GetWeakHandle(static_cast<UnkWeakTarget*>(object)));
    auto* list = reinterpret_cast<UnkHandleList_lde9730*>(ids);
    for (u32 i = 0, n = list->count; i < n; ++i) {
        UnkWeakTarget* target = TargetOf(handle.handle);
        if (TargetOf(SlotAt(list, i)->handle) == target) {
            EraseAt(list, i);
            break;
        }
    }
}

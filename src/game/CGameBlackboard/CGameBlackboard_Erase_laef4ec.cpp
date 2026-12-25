// CGameBlackboard unit: erases an owned set from the id-to-set map, by moving the last entry and id into its
// place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CGameBlackboard.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdSet_ovb0064;
using UnkIdSetMap_ovb0064 = base::global::CRntSmallDictionary<CStrId, UnkIdSet_ovb0064*>;

// An owning pointer whose object is torn down by fn_7100aef674 and then deleted.
struct UnkOwnedPtr_laef4ec {
    UnkIdSet_ovb0064* ptr;

    UnkOwnedPtr_laef4ec(UnkOwnedPtr_laef4ec&& other) {
        UnkIdSet_ovb0064* p = other.ptr;
        other.ptr = nullptr;
        ptr = p;
    }
    ~UnkOwnedPtr_laef4ec() {
        UnkIdSet_ovb0064* old = ptr;
        ptr = nullptr;
        if (old) {
            fn_7100aef674(old);
            ::operator delete(old);
        }
    }
};

struct UnkEntryArrays_laef4ec {
    UnkOwnedPtr_laef4ec* entries;
    CStrId* ids;
    u32 count;
};

UnkIdSet_ovb0064** fn_7100aef4ec(UnkIdSetMap_ovb0064* map, UnkIdSet_ovb0064** it) {
    UnkEntryArrays_laef4ec* self = reinterpret_cast<UnkEntryArrays_laef4ec*>(map);
    u32 index = static_cast<u32>(reinterpret_cast<UnkOwnedPtr_laef4ec*>(it) - self->entries);
    self->entries[index].~UnkOwnedPtr_laef4ec();
    self->ids[index].Reset();
    if (self->count - 1 != index) {
        new (&self->entries[index]) UnkOwnedPtr_laef4ec(static_cast<UnkOwnedPtr_laef4ec&&>(self->entries[self->count - 1]));
        self->entries[self->count - 1].~UnkOwnedPtr_laef4ec();
        CStrId::MoveConstruct(&self->ids[index], self->ids[self->count - 1]);
        self->ids[self->count - 1].Reset();
    }
    --self->count;
    return reinterpret_cast<UnkIdSet_ovb0064**>(&self->entries[index]);
}

// CSubAreaManager's unit (tools/tu_map.py unit 2577): the manager's destructor. Its members go last to first:
// the listeners forget their owner, the ids are released, the owned objects deleted and every list freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/DeferredSet.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkPooledId.h"
#include "game/CGameObject.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CRntVector;
using base::global::CStrId;

using UnkId = UnkPooledId<&g_string_pool>;
using UnkPathId = UnkPooledId<&g_file_path_pool>;

struct UnkIdSet_lef2390;
struct UnkSubAreaColliders;

extern void* g_unk_7101caa148[];
extern void* g_unk_7101caa1d8[];

void fn_7100ef2194(char* p0);
void fn_7100ef1c10(void* vector, u32 count);
void fn_7100d418c8(UnkSubAreaColliders* self);
void fn_7100ef2390(UnkIdSet_lef2390* self);

// Owned objects, deleted when released.
struct UnkNamedIdsPtr_leef7a4 {
    UnkNamedIds* ptr;

    ~UnkNamedIdsPtr_leef7a4() {
        UnkNamedIds* ids = ptr;
        ptr = nullptr;
        if (ids) {
            fn_7100ef1e1c(ids);
            operator delete(ids);
        }
    }
};

struct UnkOwned_leef7a4 {
    virtual void vf_0x0();
    virtual void vf_0x8();  // the deleting destructor
};
struct UnkOwnedPtr_leef7a4 {
    UnkOwned_leef7a4* ptr;

    ~UnkOwnedPtr_leef7a4() {
        UnkOwned_leef7a4* object = ptr;
        ptr = nullptr;
        if (object)
            object->vf_0x8();
    }
};

struct UnkRecord_leef7a4 {
    u8 data[0x188];

    ~UnkRecord_leef7a4() { fn_7100faa3d8(reinterpret_cast<UnkSubAreaRecord_0x188*>(this)); }
};

struct UnkIdEntry_leef7a4 {
    u8 data[0x18];
};

// The ring of 64 requests.
struct UnkRequest_leef7a4 {
    CStrId id;
    u64 field_0x8;
};
struct UnkRequestRing_leef7a4 {
    void** vtable;
    UnkRequest_leef7a4* head;
    UnkRequest_leef7a4* tail;
    u64 count;
    UnkRequest_leef7a4 entries[64];

    void Destroy() {
        vtable = &g_unk_7101caa1d8[2];
        for (UnkRequest_leef7a4* p = head; p != tail;) {
            p->id.Reset();
            ++p;
            p = p == entries + 64 ? entries : p;
        }
        head = entries;
        tail = entries;
        count = 0;
    }
};

using UnkListeners_leef7a4 = DeferredSet<DeferredCallback<bool>>;

struct UnkSubAreaMgr_leef7a4 {
    void** vtable;
    UnkListeners_leef7a4 field_0x8;
    UnkListeners_leef7a4 field_0x88;
    u8 pad_0x108[0x50];
    u8 field_0x158[0xf0];  // two sets of six id lists
    u8 field_0x248[0xf0];
    CRntVector<UnkId> field_0x338;
    CRntVector<UnkPathId> field_0x360;
    CRntVector<UnkPathId> field_0x388;
    u8 pad_0x3b0[0x8];
    CRntVector<UnkPathId> field_0x3b8;
    u8 pad_0x3e0[0x30];
    UnkRequestRing_leef7a4 field_0x410;
    CRntVector<UnkOwnedPtr_leef7a4> field_0x830;
    u8 pad_0x858[0x8];
    CRntVector<UnkRecord_leef7a4> field_0x860;
    CRntVector<UnkNamedIdsPtr_leef7a4> field_0x888;
    CRntVector<UnkNamedIdsPtr_leef7a4> field_0x8b0;
    u8 field_0x8d8[0x10];  // a chained map
    CRntVector<void*> field_0x8e8;
    u8 pad_0x910[0x10];
    u8 field_0x920[0x18];  // a CGameObject
    CRntVector<void*> field_0x938;
    CRntVector<void*> field_0x960;
    u8 pad_0x988[0x8];
    CRntVector<UnkIdEntry_leef7a4> field_0x990;
    u8 pad_0x9b8[0x8];
    CStrId field_0x9c0;
    CStrId field_0x9c8;
    CStrId field_0x9d0;
    u8 pad_0x9d8[0x8];
    char field_0x9e0[0x100];  // two events' listeners
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leef7a4, field_0x338) == 0x338, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leef7a4, field_0x830) == 0x830, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leef7a4, field_0x920) == 0x920, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leef7a4, field_0x9e0) == 0x9e0, "layout");

// The callbacks forget the set they are in; the arrays are freed.
static inline void DestroyListeners(UnkListeners_leef7a4& set) {
    for (DeferredCallback<bool>**it = set.items.data, **end = it + set.items.count; it != end; ++it)
        (*it)->owner = nullptr;
    set.items.count = 0;
    set.pending_add.count = 0;
    set.pending_remove.count = 0;
    set.pending_remove.Free();
    set.pending_add.Free();
    set.items.Free();
}

// The entries' release is out of line.
static inline void FreeEntries(CRntVector<UnkIdEntry_leef7a4>& entries) {
    if (entries.data) {
        fn_7100ef1c10(&entries, 0);
        entries.allocator->Free(entries.data);
        entries.capacity = 0;
    }
}

void fn_7100eef7a4(UnkSubAreaMgr_leef7a4* self) {
    self->vtable = &g_unk_7101caa148[2];
    fn_7100ef2194(self->field_0x9e0);
    self->field_0x9d0.~CStrId();
    self->field_0x9c8.~CStrId();
    self->field_0x9c0.~CStrId();
    FreeEntries(self->field_0x990);
    self->field_0x960.Free();
    self->field_0x938.Free();
    fn_7101043934(reinterpret_cast<UnkCameraCtrl_ovb0049*>(self->field_0x920));
    fn_7100d418c8(reinterpret_cast<UnkSubAreaColliders*>(self->field_0x8d8));
    self->field_0x8e8.Free();
    self->field_0x8b0.Free();
    self->field_0x888.Free();
    self->field_0x860.Free();
    self->field_0x830.Free();
    self->field_0x410.Destroy();
    self->field_0x3b8.Free();
    self->field_0x388.Free();
    self->field_0x360.Free();
    self->field_0x338.Free();
    fn_7100ef2390(reinterpret_cast<UnkIdSet_lef2390*>(self->field_0x248));
    fn_7100ef2390(reinterpret_cast<UnkIdSet_lef2390*>(self->field_0x158));
    DestroyListeners(self->field_0x88);
    DestroyListeners(self->field_0x8);
}

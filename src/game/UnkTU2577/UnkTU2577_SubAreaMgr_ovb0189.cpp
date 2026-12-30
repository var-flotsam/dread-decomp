// Unit 2577 of tools/tu_map.py (CSubAreaManager::CTunableSubAreaManager, no reliable name): the sub-area
// manager's request queue, its string-id slots, id lists and tables, the lookups of its objects and the
// reflected helpers that remove entries. Names and layouts are placeholders (the full ones are in
// src/game/CSubAreaManager.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CChangeStageNavMeshItemComponent.h"
#include "game/UnkArgument.h"
#include "game/UnkCameraEvent_b0058.h"
#include "game/UnkGameManager.h"
#include "game/UnkIdSet.h"
#include "game/UnkObjBRefArray_7100ee29a0.h"
#include "game/UnkObjB_b189.h"
#include "game/UnkSubArea.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkSubAreaRecord_0x188.h"
#include "game/UnkSubAreaRequestFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::reflection::UnkReflValue;

struct CSubAreaManager;
struct UnkSubArea;

// ---- fn_7100ee448c: pops the oldest queued request ----
struct UnkReqSlot_b189 {
    StringPoolEntry* id;
    UnkSubAreaRequestFlags extra;

    void ResetId() {
        if (StringPool* pool = g_string_pool) {
            if (id && id != &pool->empty) {
                --id->ref_count;
                if (id->ref_count == 0) {
                    StringPool_Release(pool, id);
                    pool = g_string_pool;
                }
            }
            id = &pool->empty;
        }
    }
    UnkReqSlot_b189(UnkReqSlot_b189&& other) {
        id = other.id;
        StringPoolEntry* empty = &g_string_pool->empty;
        other.id = empty;
        extra = other.extra;
    }
};

UnkReqSlot_b189 fn_7100ee448c(UnkReqQueue_b189* self) {
    UnkReqSlot_b189 r(reinterpret_cast<UnkReqSlot_b189&&>(*self->read));
    self->read->id.Reset();
    ++self->read;
    if (self->read == self->storage + 64)
        self->read = self->storage;
    --self->count;
    return r;
}

void fn_7100eeb24c(UnkSubAreaMgr_b190* self) {
    self->field_0x9c0 = base::global::CStrId::Empty();
    self->field_0x9c8 = self->field_0x9d0;
}

void fn_7100eeb15c(UnkSubAreaMgr_b190* self, const CStrId* id) {
    self->field_0x9c8 = base::global::CStrId::Empty();
    self->field_0x9c0 = *id;
}

// ---- fn_7100eeac18 ----
struct UnkFourIds_b189 {
    CStrId field_0x0;
    CStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
};

__attribute__((noinline)) void fn_7100eeac18(UnkFourIds_b189* self) {
    self->field_0x18.Reset();
    self->field_0x10.Reset();
    self->field_0x8.Reset();
    self->field_0x0.Reset();
}

// ---- fn_7100eecd08 ----
struct UnkMgrReset_b189;
void fn_7100ef1c10(void* list, u32 count);

void fn_7100eecd08(UnkMgrReset_b189* mgr) {
    auto* self = reinterpret_cast<UnkSubAreaMgr_b190*>(mgr);
    CSubAreaManager_Reset(reinterpret_cast<CSubAreaManager*>(self));
    self->field_0x9b8 = 0;
    self->field_0x9c0.Reset();
    self->field_0x9c8.Reset();
    self->field_0x9d0.Reset();
    fn_7100ef1c10(&self->field_0x990, 0);
}

// ---- fn_7100ee48ec ----
void fn_7100ee48ec(CSubAreaManager* manager) {
    auto* self = reinterpret_cast<UnkSubAreaMgr_b190*>(manager);
    base::file::UnkFileDevice* device = g_unk_7101d4d828;
    if (!device) {
        device = static_cast<base::file::UnkFileDevice*>(AllocateObject(0x1348, 0x3f));
        fn_71000893a8(device);
        g_unk_7101d4d828 = device;
    }
    for (CFilePathStrId *it = self->field_0x3b8.data, *end = it + self->field_0x3b8.count; it != end; ++it)
        fn_710008987c(device, it, 0);
    self->field_0x3b8.Clear();
}

// ---- reflected removals of an owned entry by index ----
static inline void* ArgPtr_b189(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

// ---- fn_7100ef0cdc: removes the owned object at an index ----
struct UnkOwnedObject_b189 {
    virtual void vf_0x0();
    virtual void vf_0x8();
};
struct UnkOwnedObjectPtr_b189 {
    UnkOwnedObject_b189* ptr;
    UnkOwnedObjectPtr_b189(UnkOwnedObjectPtr_b189&& o) {
        UnkOwnedObject_b189* t = o.ptr;
        o.ptr = nullptr;
        ptr = t;
    }
    ~UnkOwnedObjectPtr_b189() {
        UnkOwnedObject_b189* p = ptr;
        ptr = nullptr;
        if (p)
            p->vf_0x8();
    }
};

static inline void EraseAtA(base::global::CRntVector<UnkOwnedObjectPtr_b189>* self, u32 index) {
    if (index < self->count) {
        u64 i = index;
        self->data[i].~UnkOwnedObjectPtr_b189();
        for (; i < (u32)(self->count - 1); ++i) {
            UnkOwnedObjectPtr_b189* cur = &self->data[i];
            new (cur) UnkOwnedObjectPtr_b189(static_cast<UnkOwnedObjectPtr_b189&&>(cur[1]));
            (&self->data[i])[1].~UnkOwnedObjectPtr_b189();
        }
        self->count = self->count - 1;
    }
}

UnkReflValue fn_7100ef0cdc(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    UnkSubAreaMgr_b190* owner = reinterpret_cast<UnkArgument<UnkSubAreaMgr_b190>*>(obj)->field_0x8;
    u32 index = *static_cast<const u32*>(ArgPtr_b189(a));
    bool found;
    if (owner->vSubareaSetups.count > index) {
        EraseAtA(reinterpret_cast<base::global::CRntVector<UnkOwnedObjectPtr_b189>*>(&owner->vSubareaSetups), index);
        found = true;
    } else {
        found = false;
    }
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &found, false);
    return r;
}

// ---- fn_7100ef11f4: the same over the owned id sets ----
struct UnkNamedIds;
struct UnkNamedIdsPtr_b189 {
    UnkNamedIds* ptr;
    UnkNamedIdsPtr_b189(UnkNamedIdsPtr_b189&& o) {
        UnkNamedIds* t = o.ptr;
        o.ptr = nullptr;
        ptr = t;
    }
    ~UnkNamedIdsPtr_b189() {
        UnkNamedIds* p = ptr;
        ptr = nullptr;
        if (p) {
            fn_7100ef1e1c(p);
            operator delete(p);
        }
    }
};

static inline void EraseAtB(base::global::CRntVector<UnkNamedIdsPtr_b189>* self, u32 index) {
    if (index < self->count) {
        u64 i = index;
        self->data[i].~UnkNamedIdsPtr_b189();
        for (; i < (u32)(self->count - 1); ++i) {
            UnkNamedIdsPtr_b189* cur = &self->data[i];
            new (cur) UnkNamedIdsPtr_b189(static_cast<UnkNamedIdsPtr_b189&&>(cur[1]));
            (&self->data[i])[1].~UnkNamedIdsPtr_b189();
        }
        self->count = self->count - 1;
    }
}

UnkReflValue fn_7100ef11f4(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    UnkSubAreaMgr_b190* owner = reinterpret_cast<UnkArgument<UnkSubAreaMgr_b190>*>(obj)->field_0x8;
    u32 index = *static_cast<const u32*>(ArgPtr_b189(a));
    bool found;
    if (owner->vCharclassGroups.count > index) {
        EraseAtB(reinterpret_cast<base::global::CRntVector<UnkNamedIdsPtr_b189>*>(&owner->vCharclassGroups), index);
        found = true;
    } else {
        found = false;
    }
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &found, false);
    return r;
}

// ---- fn_7100ef1d24: sets the number of sub-area records ----
void fn_7100ef1d24(base::global::CRntVector<UnkSubAreaRecord_0x188>* self, u32 n) {
    self->Reserve(n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkSubAreaRecord_0x188();
    self->count = n;
}

// ---- the sub-areas' mask updates ----

void fn_7100eecf7c(void* manager, bool on, const UnkCameraEvent_b0058* event) {
    UnkSubAreaMgr_b190* self = static_cast<UnkSubAreaMgr_b190*>(manager);
    u32 current = self->field_0x9d8.bits;
    u32 bits = event->kind;
    self->field_0x9d8.bits = !on ? (current & ~bits) : (bits | current);
    if (self->field_0x860.count == 0)
        return;
    for (UnkSubArea* rec = self->field_0x860.data; rec != self->field_0x860.data + self->field_0x860.count; ++rec) {
        if (rec != self->field_0x3f0 && (self->field_0x110 == 0 || rec != self->field_0x3f8))
            fn_7100fac120(rec, UnkMask(event->kind), on, true, self->field_0x3f0,
                          false);
        fn_7100facf04(rec, UnkMask(event->kind), on);
    }
}

// ---- the object table and its lookups ----
struct UnkTracker_71008618cc;

struct UnkAreaObject_b189 {
    u8 pad_0x0[0x158];
    UnkShape_ee29a0* field_0x158;
};

struct UnkAreaTracker_b189 {
    u8 pad_0x0[8];
    UnkAreaObject_b189** data;
    u32 count;
};

static inline UnkAreaObject_b189* LookupObject(UnkSubAreaMgr_b190* self, const StringPoolEntry* key) {
    using Map = decltype(UnkSubAreaMgr_b190::field_0x8d8);
    Map& map = self->field_0x8d8;
    if (map.buckets.count == 0)
        return nullptr;
    u32 index = key->Hash() % map.buckets.capacity;
    Map::TNode** bucket = map.buckets.data + index;
    if (!bucket)
        return nullptr;
    Map::TNode* n = *bucket;
    if (!n)
        return nullptr;
    // Contains(), then Get(): two walks of the chain.
    Map::TNode* probe = n;
    for (; probe; probe = probe->bucket_next)
        if (probe->key.data == key)
            break;
    if (!probe)
        return nullptr;
    while (n->key.data != key)
        n = n->bucket_next;
    WeakHandle* v = static_cast<WeakHandle*>(n->value.ptr);
    return v ? reinterpret_cast<UnkAreaObject_b189*>(v->target) : nullptr;
}

// ---- fn_7100ee2864 ----
struct UnkAreaEntry_b189 {
    StringPoolEntry* value;
};
UnkAreaObject_b189** fn_7100d5a990(UnkAreaTracker_b189* tracker, UnkAreaObject_b189* object);

void fn_7100ee2864(UnkSubAreaMgr_b190* self, UnkAreaEntry_b189* entry) {
    UnkAreaObject_b189* object = LookupObject(self, entry->value);
    if (!object)
        return;
    UnkAreaObject_b189** it = fn_7100d5a990(reinterpret_cast<UnkAreaTracker_b189*>(self->field_0x930), object);
    if (reinterpret_cast<UnkAreaObject_b189**>(self->field_0x930->data) + self->field_0x930->count == it)
        fn_7100d59994(reinterpret_cast<UnkTracker_71008618cc*>(self->field_0x930),
                      reinterpret_cast<base::reflection::ReflectedObject*>(object));
}

// ---- fn_7100eeb730 ----
struct UnkAreaMgr_b189;

UnkAreaObject_b189* fn_7100eeb730(UnkAreaMgr_b189* mgr, const base::math::CVector2D* pos) {
    auto* self = reinterpret_cast<UnkSubAreaMgr_b190*>(mgr);
    UnkSubArea* cur = self->field_0x3f0;
    if (!cur || cur->field_0xb0.count == 0)
        return nullptr;
    for (CStrId *it = cur->field_0xb0.data, *end = it + cur->field_0xb0.count; it != end; ++it) {
        UnkAreaObject_b189* object = LookupObject(self, it->data);
        if (!object)
            continue;
        UnkShape_ee29a0* cls = object->field_0x158;
        auto* c = cls->Kind() == 0x10 ? static_cast<UnkPolygonShape_ee29a0*>(cls) : nullptr;
        if (fn_7100d65fb0(&c->field_0xa8, pos))
            return object;
    }
    return nullptr;
}

// ---- fn_7100eecb08: erases the node of a string-id hash map ----
struct UnkHashNode_b189 {
    base::UnkStrIdMember key;
    base::global::CRntVector<void*> field_0x8;
    // The original reloads them after each link store.
    UnkHashNode_b189* next;  // 0x30: list order
    UnkHashNode_b189* prev;  // 0x38
    UnkHashNode_b189* chain;  // 0x40: bucket chain
};
static_assert(__builtin_offsetof(UnkHashNode_b189, next) == 0x30, "node layout");

struct UnkHashMap_b189 {
    base::IAllocator* allocator;
    u32 field_0x8;
    u32 count;
    UnkHashNode_b189** buckets;
    u32 field_0x18;
    u32 bucket_count;
    u8 unk_0x20[0x18];
    UnkHashNode_b189* tail;
    UnkHashNode_b189* head;
};

UnkHashNode_b189* fn_7100eecb08(UnkHashMap_b189* m, const base::UnkStrIdMember* key) {
    base::global::StringPoolEntry* k = key->data;
    u32 h = k->Hash();
    u32 i = h % m->bucket_count;
    UnkHashNode_b189** slot = m->buckets + i;
    UnkHashNode_b189* n = *slot;
    if (!n)
        return nullptr;
    UnkHashNode_b189* prev = nullptr;
    if (n->key.data != k) {
        do {
            prev = n;
            n = n->chain;
            if (!n)
                return nullptr;
        } while (n->key.data != k);
    }
    *(prev ? &prev->chain : slot) = n->chain;
    if (m->head == n)
        m->head = n->next;
    if (m->tail == n)
        m->tail = n->prev;
    if (n->prev)
        n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
    UnkHashNode_b189* next = n->next;
    n->field_0x8.Free();
    n->key.~UnkStrIdMemberOf();
    m->allocator->Free(n);
    --m->count;
    return next;
}

// ---- fn_7100eead58 ----
// The ids are destroyed by fn_7100eeac18, so they are union members (no destructor of their own).
struct UnkChangeEvent_b189 {
    union {
        CStrId field_0x0;
    };
    union {
        CStrId field_0x8;
    };
    union {
        CStrId field_0x10;
    };
    union {
        CStrId field_0x18;
    };
    u8 field_0x20;
    UnkChangeEvent_b189(const CStrId& a, const CStrId& b, const CStrId& c, const CStrId& d)
        : field_0x0(a), field_0x8(b), field_0x10(c), field_0x18(d), field_0x20(0) {}
    ~UnkChangeEvent_b189() {}
};

struct UnkSubAreaChange_b190;

static inline const char* TextOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->string.data ? id.data->string.data : g_empty_text;
}

void fn_7100eead58(CSubAreaManager* self, const CStrId& prev_a, const CStrId& prev_b, const CStrId& cur_a,
                   const CStrId& cur_b) {
    fn_7100000790("CurrentScenario.SubAreaChangeRequest", "ssss", TextOf(prev_a), TextOf(prev_b), TextOf(cur_a),
                  TextOf(cur_b));
    UnkChangeEvent_b189 event(prev_a, prev_b, cur_a, cur_b);
    fn_7100ef1608(&reinterpret_cast<UnkSubAreaMgr_b190*>(self)->field_0x9e0,
                  reinterpret_cast<const UnkSubAreaChange_b190*>(&event));
    fn_7100eeac18(reinterpret_cast<UnkFourIds_b189*>(&event));
}

// ---- fn_7100ee4550 ----
struct UnkPoppedRequest;

// What the request id's lookup hands back (+0x38 holds the previous state's data).
struct UnkSubareaNamedEntry;
struct UnkSubareaNamedList;

struct UnkGroupEntry_b189 {
    u8 pad_0x0[0x10];
    u8 field_0x10[1];
};
struct UnkGroup_b189 {
    u8 pad_0x0[8];
    u64 field_0x8;
    UnkGroupEntry_b189** field_0x10;
    u32 field_0x18;
};
struct UnkGroupVector_b189 {
    UnkGroup_b189** data;
    u32 count;
};
struct UnkPtrList_b189 {
    struct Item {
        u8 pad_0x0[0x10];
        void* field_0x10;
    };
    Item** data;
    u32 count;
};

struct UnkNamedObjectPtr_b190;
struct UnkSubAreaEntityList_b190;

struct UnkSetCounts_b189 {
    u8 pad_0x0[0x30];
    u32 field_0x30;
    u8 pad_0x34[0x2c];
    u32 field_0x60;
};

void fn_7100ee4550(CSubAreaManager* manager, const UnkPoppedRequest* request, bool a, bool b) {
    UnkSubAreaMgr_b190* self = reinterpret_cast<UnkSubAreaMgr_b190*>(manager);
    if (self->field_0x3f0) {
        UnkSubArea* found = reinterpret_cast<UnkSubArea*>(
            fn_7100fab838(reinterpret_cast<UnkSubareaNamedList*>(self->field_0x3f0), reinterpret_cast<const CStrId*>(request)));
        if (found && self->field_0x110 == 0) {
            fn_7100ee8044(manager, self->field_0x3f0->field_0x38, found, &self->field_0x158);
            if (!self->field_0x158.IsEmpty()) {
                UnkSubArea* cur = self->field_0x3f0;
                self->field_0x400 = reinterpret_cast<UnkSubareaNamedEntry*>(found);
                self->field_0x408 = a;
                self->field_0x409 = b;
                self->field_0x3f8 = cur;
                fn_7100ee6884(manager);
                return;
            }
        }
    }
    if (self->vSubareaSetups.count) {
        const CStrId* id = reinterpret_cast<const CStrId*>(request);
        for (u32 i = 0; i < self->vSubareaSetups.count; ++i) {
            UnkGroup_b189* group = *reinterpret_cast<UnkGroup_b189**>(
                fn_7100eee97c(&self->vSubareaSetups, i));
            if (group->field_0x8 == reinterpret_cast<const u64&>(*id)) {
                for (u64 j = 0; j < group->field_0x18; ++j)
                    fn_7100eee1f8(manager, reinterpret_cast<CStrId*>(group->field_0x10[j]->field_0x10), id, a, b);
                break;
            }
        }
    }
    UnkPtrList_b189* list = reinterpret_cast<UnkPtrList_b189*>(fn_71009ba31c());
    for (UnkPtrList_b189::Item **p = list->data, **e = p + list->count; p != e; ++p) {
        UnkPtrList_b189::Item* item = *p;
        fn_71009b9ee8(item ? item->field_0x10 : nullptr);
    }
}

// ---- fn_7100eecca0 ----
using base::global::StrIdBase;

// The result is a done flag in w0; the existing declarations (src/game/UnkSubareaSetupState.cpp) return void.
bool TryAcquire(UnkGameManagerSub_0x608* self, u32 kind, const CStrId& id, bool arg3) asm("_Z15fn_71011a32d8P25UnkGameManagerSub_0x608jRKN4base6global5CStrIdEb");
bool TryRelease(UnkGameManagerSub_0x608* self, u32 kind, const CStrId& id) asm("_Z15fn_71011a3574P25UnkGameManagerSub_0x608jRKN4base6global5CStrIdE");

void fn_7100eecca0(void*, bool enable) {
    UnkGameManagerSub_0x608* p = g_unk_7101d47310->field_0x608;
    const CStrId& id = reinterpret_cast<const CStrId&>(g_unk_71729daa38[4]);
    if (enable) {
        while (!TryAcquire(p, 0, id, false)) {
        }
    } else {
        while (!TryRelease(p, 0, id)) {
        }
    }
}

// ---- fn_7100ee2bd8: collects the sub-area records of the objects at a position ----
bool fn_7100ee2bd8(UnkObjMgrB_b189* mgr, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip) {
    bool any = false;
    UnkObjBRefArray_7100ee29a0* list = reinterpret_cast<UnkSubAreaMgr_b190*>(mgr)->field_0x930;
    for (UnkObjBRef_7100ee29a0 **it = list->data, **end = it + list->count; it != end; ++it) {
        UnkObjBRef_7100ee29a0* e = *it;
        UnkObjB_b189* o = e->object;
        u32 flags = o->vf_0x58() & mask;
        if (o == skip || flags == 0)
            continue;
        UnkShape_ee29a0* cls = o->field_0x158;
        auto* c = cls->Kind() == 0x10 ? static_cast<UnkPolygonShape_ee29a0*>(cls) : nullptr;
        if (!fn_7100d65fb0(&c->field_0xa8, pos))
            continue;
        UnkRecB_b189* r = fn_7100ee2d84(mgr, &o->field_0x20);
        if (r && !reinterpret_cast<UnkSubArea*>(r)->field_0x105) {
            out->PushBack(r);
            any = true;
        }
    }
    return any;
}

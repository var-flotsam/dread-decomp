// CForcedMovementAreaComponent's unit (1256): registers an actor with the component: finds or adds the actor's
// record (a vector of weak handles keyed by its string id), sets the timeline's mask, appends the handle of
// the given object and hooks the component's link into the object's link list.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAutoolAIComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

template <class V>
struct UnkIdMap;
struct UnkOwnedList;
void fn_71007ed0ac(UnkIdMap<UnkOwnedList>* self, u32 capacity);
template <class Tag>
struct UnkSlotArray;
struct UnkTag_71007ed25c;
void fn_71007ed25c(UnkSlotArray<UnkTag_71007ed25c>* self, u32 capacity);
struct UnkFmaSelf_a564;
struct UnkFmaActor_a564;
void fn_71007eaa40(UnkFmaSelf_a564* self, UnkFmaActor_a564* actor);

__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ab60;

// The all-bits mask of the request, built once behind two guards (its flag value, then the mask).
extern u32 g_unk_7101d57cb8;
extern u64 g_unk_7101d57cc0;
extern u8 g_unk_7101d57cc8;
extern u64 g_unk_7101d57cd0;
extern "C" int __cxa_guard_acquire(u64*);
extern "C" void __cxa_guard_release(u64*);

static inline u32 RequestMask() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cc0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cc0)) {
            if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cd0), __ATOMIC_ACQUIRE) & 1), 0)) {
                if (__cxa_guard_acquire(&g_unk_7101d57cd0)) {
                    *reinterpret_cast<u32*>(&g_unk_7101d57cc8) = 0;
                    __cxa_guard_release(&g_unk_7101d57cd0);
                }
            }
            g_unk_7101d57cb8 = (u8)~g_unk_7101d57cc8;
            __cxa_guard_release(&g_unk_7101d57cc0);
        }
    }
    return g_unk_7101d57cb8;
}

using UnkHandleVec_a564 = base::global::CRntVector<WeakHandle*>;

// A node of the object's link list.
struct UnkLinkNode_a564 {
    void* link;
    UnkLinkNode_a564* next;
};

struct UnkFmaActor_a564 : UnkWeakTarget {
    u8 pad_0x8[0x28];
    base::global::CStrId id;  // 0x30
    u8 pad_0x38[0xf8];
    u32 link_count;  // 0x130
    u8 pad_0x134[4];
    UnkLinkNode_a564* link_head;  // 0x138
    UnkLinkNode_a564* link_tail;  // 0x140
    base::IAllocator* link_allocator;  // 0x148
    u32 link_flags;  // 0x150
    u8 pad_0x154[0x84];
    void* field_0x1d8;
    u8 pad_0x1e0[0x20];
    void* field_0x200;
    u8 pad_0x208[0x58];
    void* field_0x260;
};
static_assert(__builtin_offsetof(UnkFmaActor_a564, link_count) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkFmaActor_a564, field_0x260) == 0x260, "layout");

struct UnkFmaRecords_a564 {
    UnkHandleVec_a564* records;  // 0x48
    base::global::CStrId* ids;   // 0x50
    u32 count;                   // 0x58
    u32 capacity;                // 0x5c
    u32 step;                    // 0x60

    UnkHandleVec_a564* Find(const base::global::CStrId& key) {
        for (u32 i = 0; i < count; ++i) {
            if (ids[i].data == key.data)
                return &records[i];
        }
        return &records[count];
    }
};

struct UnkFmaSelf_a564 {
    u8 pad_0x0[0x18];
    UnkEvacPart_b61* owner;  // 0x18
    u8 pad_0x20[0x18];
    u8 link[0x10];  // 0x38
    u8 pad_0x48_[0];
    UnkFmaRecords_a564 records;  // 0x48
};
static_assert(__builtin_offsetof(UnkFmaSelf_a564, records) == 0x48, "layout");

// A counted reference to a weak handle, held while it is appended.
struct UnkHandleRef_a564 {
    WeakHandle* handle;

    explicit UnkHandleRef_a564(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_a564() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

static inline WeakHandle* WeakHandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

// A slot of a record: a counted reference to a weak handle.
struct UnkHandleSlot_a564 {
    WeakHandle* handle;

    void Assign(WeakHandle* p) {
        if (p) {
            ++p->ref_count;
            if (WeakHandle* old = handle) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            handle = p;
        }
    }
};

static inline void AppendHandle(UnkHandleVec_a564& list, const UnkHandleRef_a564& value) {
    u32 n = list.count;
    u32 new_capacity = list.capacity;
    if (new_capacity <= n && list.step != 0)
        new_capacity = list.GrownCapacity(n);
    // A capacity that doesn't grow past the count (no step) hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_71007ed25c(reinterpret_cast<UnkSlotArray<UnkTag_71007ed25c>*>(&list), new_capacity);
    UnkHandleSlot_a564* slot = new (&list.data[list.count]) UnkHandleSlot_a564();
    slot->Assign(value.handle);
    ++list.count;
}

void fn_71007ea564(UnkFmaSelf_a564* self, UnkWeakTarget* object, UnkFmaActor_a564* actor) {
    UnkFmaRecords_a564& table = self->records;
    UnkHandleVec_a564* record = table.Find(actor->id);
    if (!actor->field_0x200 || !actor->field_0x1d8)
        return;
    if (actor->field_0x260 && fn_710113d83c(actor->field_0x260))
        return;
    if (record == &table.records[table.count]) {
        fn_71007eaa40(self, actor);
        UnkHandleVec_a564 fresh(0xf);
        if (table.count == table.capacity)
            fn_71007ed0ac(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(&table), table.count + table.step);
        new (&table.ids[table.count]) base::global::CStrId(actor->id);
        new (&table.records[table.count]) UnkHandleVec_a564(static_cast<UnkHandleVec_a564&&>(fresh));
        u32 n = ++table.count;
        UnkHandleVec_a564* end = &table.records[n];
        record = n ? end - 1 : end;
        if (auto* timeline = reinterpret_cast<UnkTimelineComponent*>(fn_71003c6c3c(self->owner))) {
            u32 mask = RequestMask();
            fn_7100a2cb7c(timeline, &g_unk_710164ab60, &mask, false, -1.0f);
        }
    }

    {
        UnkHandleRef_a564 handle(WeakHandleOf(object));
        AppendHandle(*record, handle);
    }

    UnkLinkNode_a564* node = actor->link_head;
    if (node) {
        for (s32 i = 0; node; node = node->next, ++i) {
            if (node->link == self->link) {
                if (i >= 0)
                    return;
                break;
            }
        }
    }
    auto* added = static_cast<UnkLinkNode_a564*>(actor->link_allocator->Allocate(0x10, 8, actor->link_flags));
    if (!added)
        return;
    added->link = self->link;
    added->next = nullptr;
    if (actor->link_count == 0) {
        actor->link_head = actor->link_tail = added;
        actor->link_count = 1;
    } else {
        actor->link_tail->next = added;
        added->next = nullptr;
        actor->link_tail = added;
        actor->link_count = actor->link_count + 1;
    }
}

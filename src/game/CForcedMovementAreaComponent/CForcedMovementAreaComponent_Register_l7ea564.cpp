// CForcedMovementAreaComponent's unit (1256): finds or adds the record (a vector of weak handles) of the
// toucher's id, appends the handle of the hit object and hooks the component's link into its link list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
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

struct UnkForcedAreaTouch_l7e9ee8;
struct UnkTouchHit_l7e9ee8;
struct UnkTouchPos_l7e9ee8;
void fn_71007eaa40(UnkForcedAreaTouch_l7e9ee8* self, UnkTouchPos_l7e9ee8* actor);

__attribute__((visibility("hidden"))) extern const u64 g_unk_710164ab60;

using UnkHandleVec_l7ea564 = base::global::CRntVector<WeakHandle*>;

// A node of the object's link list.
struct UnkLinkNode_l7ea564 {
    void* link;
    UnkLinkNode_l7ea564* next;
};

// The object whose link list the component hooks into.
struct UnkHitObject_l7ea564 : UnkWeakTarget {
    u8 pad_0x8[0x128];
    u32 link_count;  // 0x130
    u8 pad_0x134[4];
    UnkLinkNode_l7ea564* link_head;  // 0x138
    UnkLinkNode_l7ea564* link_tail;  // 0x140
    base::IAllocator* link_allocator;  // 0x148
    u32 link_flags;  // 0x150

    s32 IndexOfLink(const void* link) const {
        u32 index = 0;
        for (UnkLinkNode_l7ea564* node = link_head; node; node = node->next, ++index) {
            if (node->link == link)
                return index;
        }
        return -1;
    }

    void AddLink(void* link) {
        auto* node = static_cast<UnkLinkNode_l7ea564*>(link_allocator->Allocate(0x10, 8, link_flags));
        if (!node)
            return;
        node->link = link;
        node->next = nullptr;
        if (link_count == 0) {
            link_head = link_tail = node;
            link_count = 1;
        } else {
            link_tail->next = node;
            node->next = nullptr;
            link_tail = node;
            ++link_count;
        }
    }
};
static_assert(__builtin_offsetof(UnkHitObject_l7ea564, link_count) == 0x130, "layout");

// The actor the records are keyed by.
struct UnkToucher_l7ea564 {
    u8 pad_0x0[0x30];
    base::global::CStrId id;  // 0x30
    u8 pad_0x38[0x1a0];
    void* field_0x1d8;
    u8 pad_0x1e0[0x20];
    void* field_0x200;
    u8 pad_0x208[0x58];
    void* field_0x260;
};
static_assert(__builtin_offsetof(UnkToucher_l7ea564, field_0x260) == 0x260, "layout");

struct UnkRecords_l7ea564 {
    UnkHandleVec_l7ea564* records;  // 0x0
    base::global::CStrId* ids;      // 0x8
    u32 count;                      // 0x10
    u32 capacity;                   // 0x14
    u32 step;                       // 0x18

    UnkHandleVec_l7ea564* Find(const base::global::CStrId& key) {
        for (u32 i = 0; i < count; ++i) {
            if (ids[i].data == key.data)
                return &records[i];
        }
        return &records[count];
    }

    UnkHandleVec_l7ea564& Add(const base::global::CStrId& key, UnkHandleVec_l7ea564&& value) {
        if (count == capacity)
            fn_71007ed0ac(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(this), count + step);
        new (&ids[count]) base::global::CStrId(key);
        new (&records[count]) UnkHandleVec_l7ea564(static_cast<UnkHandleVec_l7ea564&&>(value));
        u32 n = ++count;
        UnkHandleVec_l7ea564* end = &records[n];
        return n ? end[-1] : records[0];
    }
};

struct UnkArea_l7ea564 {
    u8 pad_0x0[0x18];
    UnkEvacPart_b61* owner;  // 0x18
    u8 pad_0x20[0x18];
    u8 link[0x10];               // 0x38
    UnkRecords_l7ea564 records;  // 0x48
};
static_assert(__builtin_offsetof(UnkArea_l7ea564, records) == 0x48, "layout");

// A counted reference to a weak handle, held while it is appended.
struct UnkHandleRef_l7ea564 {
    WeakHandle* handle;

    explicit UnkHandleRef_l7ea564(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_l7ea564() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A slot of a record: a counted reference to a weak handle.
struct UnkHandleSlot_l7ea564 {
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

static inline void Append(UnkHandleVec_l7ea564& list, const UnkHandleRef_l7ea564& value) {
    u32 n = list.count;
    u32 new_capacity = list.capacity;
    if (new_capacity <= n && list.step != 0)
        new_capacity = list.GrownCapacity(n);
    // A capacity that doesn't grow past the count (no step) hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_71007ed25c(reinterpret_cast<UnkSlotArray<UnkTag_71007ed25c>*>(&list), new_capacity);
    UnkHandleSlot_l7ea564* slot = new (&list.data[list.count]) UnkHandleSlot_l7ea564();
    slot->Assign(value.handle);
    ++list.count;
}

void fn_71007ea564(UnkForcedAreaTouch_l7e9ee8* self, UnkTouchHit_l7e9ee8* hit, UnkTouchPos_l7e9ee8* toucher) {
    auto* area = reinterpret_cast<UnkArea_l7ea564*>(self);
    auto* object = reinterpret_cast<UnkHitObject_l7ea564*>(hit);
    auto* actor = reinterpret_cast<UnkToucher_l7ea564*>(toucher);

    UnkRecords_l7ea564& table = area->records;
    UnkHandleVec_l7ea564* record = table.Find(actor->id);
    if (!actor->field_0x200 || !actor->field_0x1d8)
        return;
    if (actor->field_0x260 && fn_710113d83c(actor->field_0x260))
        return;
    if (record == &table.records[table.count]) {
        fn_71007eaa40(self, toucher);
        record = &table.Add(actor->id, UnkHandleVec_l7ea564(0xf));
        if (auto* timeline = reinterpret_cast<UnkTimelineComponent*>(fn_71003c6c3c(area->owner))) {
            alignas(8) u32 mask = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_710164ab60, &mask, false, -1.0f);
        }
    }

    {
        UnkHandleRef_l7ea564 handle(GetWeakHandle(object));
        Append(*record, handle);
    }

    if (object->IndexOfLink(area->link) >= 0)
        return;
    object->AddLink(area->link);
}

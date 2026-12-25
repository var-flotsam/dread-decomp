// CForcedMovementAreaComponent's unit (1256): finds the record kept for the collision's id and, in it, the
// reference whose target has the hit's id; unregisters the component's listener from that target's list and drops
// the reference. A record left empty ends and is erased.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkSList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkForcedMovementArea_A5_b68;
struct UnkForcedMovementArg_A5_b68;
void fn_71007ec5e4(UnkForcedMovementArea_A5_b68* self, UnkForcedMovementArg_A5_b68* arg);
void* fn_71007ec684(char* array, void* it);

struct UnkAreaListenersTag_l7e9ba4;
using UnkAreaListeners_l7e9ba4 = base::UnkSList<UnkAreaListenersTag_l7e9ba4>;
using UnkAreaListenerNode_l7e9ba4 = UnkAreaListeners_l7e9ba4::Node;

static inline s32 IndexOf(UnkAreaListeners_l7e9ba4* list, u64 value) {
    u32 i = 0;
    for (UnkAreaListenerNode_l7e9ba4* n = list->head; n; n = n->next, ++i) {
        if (n->value == value)
            return static_cast<s32>(i);
    }
    return -1;
}

static inline UnkAreaListenerNode_l7e9ba4* Find(UnkAreaListeners_l7e9ba4* list, u64 value) {
    for (UnkAreaListenerNode_l7e9ba4* n = list->head; n; n = n->next) {
        if (n->value == value)
            return n;
    }
    return nullptr;
}

// Unlinks `node` from the list and frees it.
static inline void Erase(UnkAreaListeners_l7e9ba4* list, UnkAreaListenerNode_l7e9ba4* node) {
    UnkAreaListenerNode_l7e9ba4* prev = nullptr;
    UnkAreaListenerNode_l7e9ba4* it = list->head;
    while (it) {
        UnkAreaListenerNode_l7e9ba4* cur = it;
        UnkAreaListenerNode_l7e9ba4* next = it->next;
        it = next;
        if (cur != node) {
            prev = cur;
            continue;
        }
        if (prev) {
            prev->next = next;
            if (list->tail == node)
                list->tail = prev;
        } else {
            list->head = next;
        }
        if (--list->count == 0) {
            list->head = nullptr;
            list->tail = nullptr;
        }
        list->allocator->Free(node);
        return;
    }
}

struct UnkAreaTarget_l7e9ba4 {
    u8 pad_0x0[0x20];
    u64 id;  // 0x20
    u8 pad_0x28[0x100];
    UnkAreaListeners_l7e9ba4 listeners;  // 0x128
};

struct UnkAreaRefObject_l7e9ba4 : UnkRefObject {
    UnkAreaTarget_l7e9ba4* target;  // 0x10
};

// A counted reference to a target.
struct UnkAreaRef_l7e9ba4 {
    UnkAreaRefObject_l7e9ba4* ptr;

    UnkAreaRef_l7e9ba4(const UnkAreaRef_l7e9ba4& other) {
        ptr = nullptr;
        if (UnkAreaRefObject_l7e9ba4* p = other.ptr) {
            ++p->ref_count;
            if (UnkAreaRefObject_l7e9ba4* old = ptr) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            ptr = p;
        }
    }
    ~UnkAreaRef_l7e9ba4() {
        if (UnkAreaRefObject_l7e9ba4* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkAreaTarget_l7e9ba4* Target() const { return ptr ? ptr->target : nullptr; }
};

using UnkAreaRefs_l7e9ba4 = base::global::CRntVector<UnkAreaRef_l7e9ba4>;

// Records with a string id alongside each.
struct UnkAreaRecords_l7e9ba4 {
    UnkAreaRefs_l7e9ba4* records;
    base::global::CStrId* ids;
    u32 count;

    UnkAreaRefs_l7e9ba4* Find(const base::global::CStrId& id) {
        u32 n = count;
        for (u32 i = 0; i < n; ++i) {
            if (ids[i] == id)
                return &records[i];
        }
        return &records[n];
    }
    UnkAreaRefs_l7e9ba4* End() { return &records[count]; }
};

// A forward iterator over the references.
struct UnkAreaRefIter_l7e9ba4 {
    UnkAreaRef_l7e9ba4* ref;

    UnkAreaRef_l7e9ba4& operator*() const { return *ref; }
    UnkAreaRefIter_l7e9ba4& operator++() {
        ++ref;
        return *this;
    }
    bool operator!=(const UnkAreaRefIter_l7e9ba4& other) const { return ref != other.ref; }
};

static inline UnkAreaRefIter_l7e9ba4 Begin(UnkAreaRefs_l7e9ba4& refs) { return {refs.data}; }
static inline UnkAreaRefIter_l7e9ba4 End(UnkAreaRefs_l7e9ba4& refs) { return {refs.data + refs.count}; }

// The reference whose target has the given id, or the end.
static inline UnkAreaRefIter_l7e9ba4 Find(UnkAreaRefs_l7e9ba4& refs, const u64& id) {
    for (UnkAreaRefIter_l7e9ba4 it = Begin(refs); it != End(refs); ++it) {
        if (id == (*it).ptr->target->id)
            return it;
    }
    return End(refs);
}

// Moves the reference after `index` down into its place.
static inline void MoveNextDown(UnkAreaRefs_l7e9ba4& refs, u64 index) {
    UnkAreaRef_l7e9ba4* at = &refs.data[index];
    new (at) UnkAreaRef_l7e9ba4(at[1]);
    (&refs.data[index])[1].~UnkAreaRef_l7e9ba4();
}

// Destroys the reference at `index` and moves the later ones down.
static inline void EraseAt(UnkAreaRefs_l7e9ba4& refs, u32 index) {
    if (index >= refs.count)
        return;
    refs.data[index].~UnkAreaRef_l7e9ba4();
    for (u64 i = index; i < refs.count - 1; ++i)
        MoveNextDown(refs, i);
    refs.count = refs.count - 1;
}

struct UnkForcedMovementArea_l7e9ba4 {
    u8 pad_0x0[0x38];
    u8 listener[0x10];               // 0x38
    UnkAreaRecords_l7e9ba4 records;  // 0x48
};

struct UnkAreaWhat_l7e9ba4 {
    u8 pad_0x0[0x20];
    u64 id;  // 0x20
};

struct UnkAreaWho_l7e9ba4 {
    u8 pad_0x0[0x30];
    base::global::CStrId id;  // 0x30
};

// The component and the hit as the unit's caller names them (CForcedMovementAreaComponent_Area_ovb0124.cpp).
struct UnkForcedAreaUpdate_ovb0124;
struct UnkAreaHit_ovb0124;

void fn_71007e9ba4(UnkForcedAreaUpdate_ovb0124* component, UnkAreaHit_ovb0124* hit, void* collision) {
    auto* self = reinterpret_cast<UnkForcedMovementArea_l7e9ba4*>(component);
    auto* what = reinterpret_cast<UnkAreaWhat_l7e9ba4*>(hit);
    auto* who = static_cast<UnkAreaWho_l7e9ba4*>(collision);
    UnkAreaRefs_l7e9ba4* refs = self->records.Find(who->id);
    if (refs == self->records.End())
        return;

    UnkAreaRefIter_l7e9ba4 it = Find(*refs, what->id);

    UnkAreaListeners_l7e9ba4* list = &(*it).Target()->listeners;
    u64 key = reinterpret_cast<u64>(self->listener);
    if (IndexOf(list, key) >= 0) {
        if (UnkAreaListenerNode_l7e9ba4* node = Find(list, key))
            Erase(list, node);
    }

    EraseAt(*refs, it.ref - refs->data);
    if (refs->count == 0) {
        fn_71007ec5e4(reinterpret_cast<UnkForcedMovementArea_A5_b68*>(self),
                      reinterpret_cast<UnkForcedMovementArg_A5_b68*>(who));
        fn_71007ec684(reinterpret_cast<char*>(&self->records), refs);
    }
}

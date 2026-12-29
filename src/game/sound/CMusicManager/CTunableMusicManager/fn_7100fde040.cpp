// sound::CMusicManager::CTunableMusicManager's unit (tools/tu_map.py): grows the slot array (+0xe0 of the
// manager) to at least the given capacity, copying each slot's node list into the new storage and
// destroying the old slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/UnkMusicElement_7100fddcb4.h"
#include "types.h"

namespace {

// A node of a slot's list: the entry, then the links.
struct UnkMusicNode_lfde040 : UnkMusicElement_7100fddcb4 {
    UnkMusicNode_lfde040* next;  // 0x60
    UnkMusicNode_lfde040* prev;  // 0x68

    // Copies the entry, unlinked.
    explicit UnkMusicNode_lfde040(const UnkMusicElement_7100fddcb4& entry)
        : UnkMusicElement_7100fddcb4(entry), next(nullptr), prev(nullptr) {}
};
static_assert(sizeof(UnkMusicNode_lfde040) == 0x70, "UnkMusicNode_lfde040 layout");

// A slot (UnkMusicSlot_0x38) as its copy reads it: a node list whose vtable's first slot destroys it.
struct UnkMusicSlotList_lfde040 {
    char* vtable;
    u32 count;
    UnkMusicNode_lfde040* head;
    UnkMusicNode_lfde040* tail;
    u32 flags;
    base::IAllocator* allocator;
    void* field_0x30;

    // Appends a copy of `node`; nothing when the allocation fails.
    void PushBack(const UnkMusicElement_7100fddcb4& entry) {
        void* mem = allocator->Allocate(sizeof(UnkMusicNode_lfde040), 8, flags);
        if (!mem)
            return;
        UnkMusicNode_lfde040* n = new (mem) UnkMusicNode_lfde040(entry);
        if (count) {
            tail->next = n;
            n->prev = tail;
            tail = n;
            ++count;
        } else {
            head = n;
            tail = n;
            count = 1;
        }
    }

    // The copy: the base list's (its vtable, the nodes), then the slot's own.
    UnkMusicSlotList_lfde040(const UnkMusicSlotList_lfde040& other) {
        vtable = g_unk_7101cac270 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        flags = other.flags;
        allocator = other.allocator;
        for (UnkMusicNode_lfde040* n = other.head; n; n = n->next)
            PushBack(*n);
        vtable = g_unk_7101cac250 + 0x10;
        field_0x30 = other.field_0x30;
    }

    void Destroy() { (*reinterpret_cast<void (**)(UnkMusicSlotList_lfde040*)>(vtable))(this); }
};
static_assert(sizeof(UnkMusicSlotList_lfde040) == sizeof(UnkMusicSlot_0x38), "UnkMusicSlotList_lfde040 layout");

}  // namespace

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100fde040(base::global::CRntVector<UnkMusicSlot_0x38>* v, u32 n) {
    if (v->capacity < n) {
        UnkMusicSlotList_lfde040* p = static_cast<UnkMusicSlotList_lfde040*>(
            v->allocator->Allocate((u64)n * sizeof(UnkMusicSlotList_lfde040), 8, v->flags));
        if (v->data) {
            UnkMusicSlotList_lfde040* src = reinterpret_cast<UnkMusicSlotList_lfde040*>(v->data);
            UnkMusicSlotList_lfde040* dst = p;
            for (u32 i = 0; i < v->count; ++i, ++dst, ++src) {
                new (dst) UnkMusicSlotList_lfde040(*src);
                src->Destroy();
            }
            v->allocator->Free(v->data);
        }
        v->data = reinterpret_cast<UnkMusicSlot_0x38*>(p);
        v->capacity = n;
    }
}

// base::reflection's unit (tools/tu_map.py, unit 271): adds an entry's object to a list unless the sorted
// entries a cursor walks already hold it; the cursor first skips the entries ordered before it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CRntVectorInsertElement.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkSortedEntry_l1f181c {
    void* object;  // 0x0
    u64 key;       // 0x8
    s32 order;     // 0x10
};

// The bounds-checked element access of the original's RntVector.h.
static inline const UnkSortedEntry_l1f181c& At(const base::global::CRntVector<UnkSortedEntry_l1f181c>& v, u32 i) {
    if (i >= v.count)
        __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
    return v.data[i];
}

struct UnkObjectRef_l1f181c {
    void* object;

    explicit UnkObjectRef_l1f181c(void* o) : object(o) {}
    ~UnkObjectRef_l1f181c() {}
};

using UnkObjectList_l1f181c = base::global::CRntVector<UnkObjectRef_l1f181c>;

// CRntVector's PushBack, including its hang, with the elements moved over one by one.
static inline void Append(UnkObjectList_l1f181c* list, UnkObjectRef_l1f181c&& value) {
    u32 n = list->count;
    u32 old_capacity = list->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list->step != 0)
        new_capacity = list->GrownCapacity(n);
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    UnkObjectRef_l1f181c* data;
    if (old_capacity < new_capacity) {
        data = static_cast<UnkObjectRef_l1f181c*>(base::global::MoveElementsToNewBlock(list, new_capacity));
        n = list->count;
        list->data = data;
        list->capacity = new_capacity;
    } else {
        data = list->data;
    }
    new (&data[n]) UnkObjectRef_l1f181c(static_cast<UnkObjectRef_l1f181c&&>(value));
    ++list->count;
}

struct UnkSortedCursor_l1f181c {
    void* source;                                                     // 0x0: the cursor walks only when set
    UnkObjectList_l1f181c* list;                                      // 0x8
    const base::global::CRntVector<UnkSortedEntry_l1f181c>* entries;  // 0x10
    u32 end;                                                          // 0x18
    u32 index;                                                        // 0x1c

    // The entry the cursor stands on, null at the end.
    inline const UnkSortedEntry_l1f181c* Current() const {
        return index < end ? &At(*entries, index) : nullptr;
    }
};

// The walk and its members as the caller (fn_71001ef660) has them: here a cursor and its sorted entries.
struct UnkMemberWalk_f660;
struct UnkMember_f660;

void fn_71001f181c(UnkMemberWalk_f660* walk, UnkMember_f660* member) {
    UnkSortedCursor_l1f181c* self = reinterpret_cast<UnkSortedCursor_l1f181c*>(walk);
    const UnkSortedEntry_l1f181c* entry = reinterpret_cast<const UnkSortedEntry_l1f181c*>(member);
    if (self->source) {
        u64 key = entry->key;
        s32 order = entry->order;
        for (; self->index < self->end; ++self->index) {
            const UnkSortedEntry_l1f181c& e = At(*self->entries, self->index);
            if (!(e.order < order || (e.order == order && e.key < key)))
                break;
        }
        const UnkSortedEntry_l1f181c* found = self->Current();
        if (found && found->order == entry->order && found->object == entry->object)
            return;
        Append(self->list, UnkObjectRef_l1f181c(entry->object));
        return;
    }
    Append(self->list, UnkObjectRef_l1f181c(entry->object));
}

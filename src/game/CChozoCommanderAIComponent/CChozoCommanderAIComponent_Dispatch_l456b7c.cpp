// Unit 665 (CChozoCommanderAIComponent's neighbours): sends a message to every listener (newest first),
// dropping those that report it handled, then applies the queued removals and additions.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "types.h"

using base::global::CStrId;

// A growable list of string ids (CRntVector's layout) whose growth moves the ids over, releasing the
// moved-from ones in two steps.
struct UnkIdList_l457274 {
    CStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkIdList_l457274(const UnkIdList_l457274& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        Reserve(other.capacity);
        if (other.count != 0) {
            const CStrId* end = other.data + other.count;
            for (const CStrId* p = other.data; p != end; ++p)
                PushBack(*p);
        }
    }
    ~UnkIdList_l457274() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].Reset();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    void Reserve(u32 n) {
        if (capacity < n) {
            CStrId* p = static_cast<CStrId*>(allocator->Allocate((u64)n * sizeof(CStrId), 8, flags));
            if (CStrId* old = data) {
                u64 j = 0;
                for (u32 i = 0; i < count; ++i, ++j, ++old) {
                    CStrId::MoveConstruct(&p[j], *old);
                    old->Reset();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void PushBack(const CStrId& id) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) CStrId(id);
        ++count;
    }
};

struct UnkMsg_l457274 {
    u32 field_0x0;
    base::UnkPooledStrId<g_string_pool> id;  // 0x8
    UnkIdList_l457274 ids;                      // 0x10
};
static_assert(sizeof(UnkMsg_l457274) == 0x38, "UnkMsg_l457274 layout");

struct UnkMsgHandler_l457274 {
    void* context;
    u32 (*fn)(void* context, UnkMsg_l457274 msg);
};

u32 fn_7100457274(UnkMsgHandler_l457274* handler, const UnkMsg_l457274& msg);

struct UnkListener_l456b7c {
    void* field_0x0;
    UnkMsgHandler_l457274 handler;  // 0x8
};

struct UnkDispatcher_l456b7c {
    base::global::CRntVector<UnkListener_l456b7c*> listeners;  // 0x0
    base::global::CRntVector<UnkListener_l456b7c*> added;      // 0x28
    base::global::CRntVector<UnkListener_l456b7c*> removed;    // 0x50
    bool dispatching;                                          // 0x78
};

// The listeners' GrowAt.
UnkListener_l456b7c** fn_7100457124(UnkDispatcher_l456b7c* self, u32 index);

// Removes the element at `index` by moving the last one into its place.
static inline void EraseUnordered(base::global::CRntVector<UnkListener_l456b7c*>& list, u32 index) {
    u32 last = list.count - 1;
    if (last > index)
        list.data[index] = list.data[last];
    list.count = last;
}

// Removes `listener` from `list`, if it is there, by moving the last one into its place.
static inline void RemoveUnordered(base::global::CRntVector<UnkListener_l456b7c*>& list,
                                   UnkListener_l456b7c* const& listener) {
    u32 count = list.count;
    UnkListener_l456b7c** entry = list.data;
    for (u64 i = 0; count != i; ++i, ++entry) {
        if (*entry == listener) {
            u32 last = count - 1;
            if (last > static_cast<u32>(i))
                *entry = list.data[last];
            list.count = last;
            return;
        }
    }
}

void fn_7100456b7c(void* callbacks, const UnkMlogMessage_b42a1* message) {
    auto* self = static_cast<UnkDispatcher_l456b7c*>(callbacks);
    const auto& msg = *reinterpret_cast<const UnkMsg_l457274*>(message);
    self->dispatching = true;
    for (s32 i = self->listeners.count - 1; i >= 0; --i) {
        UnkListener_l456b7c* listener = *fn_7100457124(self, i);
        if (fn_7100457274(&listener->handler, UnkMsg_l457274(msg))) {
            listener->field_0x0 = nullptr;
            if (self->listeners.count > static_cast<u32>(i))
                EraseUnordered(self->listeners, i);
        }
    }
    self->dispatching = false;

    for (UnkListener_l456b7c* const& listener : self->removed)
        RemoveUnordered(self->listeners, listener);
    self->removed.Clear();

    for (UnkListener_l456b7c* listener : self->added)
        self->listeners.PushBack(listener);
    self->added.Clear();
}

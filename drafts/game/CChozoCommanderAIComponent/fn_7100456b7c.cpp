// Unit 665 (CChozoCommanderAIComponent's neighbours): sends a message to every listener of a dispatcher
// (newest first), dropping those that report it handled, then applies the removals and additions queued
// meanwhile. Names and layouts are placeholders.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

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

struct UnkListener {
    void* field_0x0;
    UnkMsgHandler_l457274 handler;  // 0x8
};

struct UnkDispatcher {
    base::global::CRntVector<UnkListener*> listeners;  // 0x0
    base::global::CRntVector<UnkListener*> added;      // 0x28
    base::global::CRntVector<UnkListener*> removed;    // 0x50
    bool dispatching;  // 0x78
};

UnkListener** fn_7100457124(UnkDispatcher* self, u32 index);

void fn_7100456b7c(UnkDispatcher* self, const UnkMsg_l457274& msg) {
    self->dispatching = true;
    s32 i = self->listeners.count;
    while (--i >= 0) {
        UnkListener* listener = *fn_7100457124(self, i);
        UnkMsg_l457274 copy = msg;
        bool handled = fn_7100457274(&listener->handler, copy);
        if (handled) {
            listener->field_0x0 = nullptr;
            u32 n = self->listeners.count;
            if (n > (u32)i) {
                u32 last = n - 1;
                if (last > (u32)i)
                    self->listeners.data[i] = self->listeners.data[last];
                self->listeners.count = last;
            }
        }
    }
    self->dispatching = false;

    for (UnkListener** r = self->removed.begin(); r != self->removed.end(); ++r) {
        u32 n = self->listeners.count;
        for (u32 j = 0; j < n; ++j) {
            if (self->listeners.data[j] == *r) {
                u32 last = n - 1;
                if (last > j)
                    self->listeners.data[j] = self->listeners.data[last];
                self->listeners.count = last;
                break;
            }
        }
    }
    self->removed.count = 0;

    for (UnkListener** a = self->added.begin(); a != self->added.end(); ++a)
        self->listeners.PushBack(*a);
    self->added.count = 0;
}

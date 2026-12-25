// CGunComponent unit: sends an event to every listener, last first, dropping each listener whose callback
// returns nonzero, then applies the removals and additions queued meanwhile.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkGunEvent_l841f60 {
    CStrId id;
    u32 field_0x8;
    u8 field_0xc;
};

struct UnkGunListener_l841f60 {
    void* owner;
    void* context;                                               // 0x8
    s32 (*callback)(void* context, UnkGunEvent_l841f60 event);  // 0x10

    s32 Invoke(UnkGunEvent_l841f60 event) { return callback(context, event); }
};

using UnkGunListeners_l841f60 = CRntVector<UnkGunListener_l841f60*>;

struct UnkGunDispatcher_l841f60 {
    UnkGunListeners_l841f60 listeners;       // 0x0
    UnkGunListeners_l841f60 pendingAdds;     // 0x28
    UnkGunListeners_l841f60 pendingRemoves;  // 0x50
    bool dispatching;                        // 0x78
};

// The listener at `index`, growing the array to cover it first (CRntVector::GrowAt, out of line).
UnkGunListener_l841f60*& fn_710084227c(UnkGunDispatcher_l841f60* self, u32 index);

// Removes the listener at `index`; the last one takes its place.
static inline void RemoveAt(UnkGunListeners_l841f60& v, u32 index) {
    if (index < v.count) {
        u32 last = v.count - 1;
        if (index < last)
            v.data[index] = v.data[last];
        v.count = last;
    }
}

// Removes the first entry equal to `listener`, the same way.
static inline void Remove(UnkGunListeners_l841f60& v, UnkGunListener_l841f60* const& listener) {
    u32 count = v.count;
    if (count == 0)
        return;
    UnkGunListener_l841f60** data = v.data;
    UnkGunListener_l841f60** slot = data;
    for (u64 i = 0; i != count; ++i, ++slot) {
        if (*slot == listener) {
            u32 last = count - 1;
            if (static_cast<u32>(i) < last)
                *slot = data[last];
            v.count = last;
            return;
        }
    }
}

void fn_7100841f60(UnkGunDispatcher_l841f60* self, UnkGunEvent_l841f60 event) {
    self->dispatching = true;
    for (s32 i = self->listeners.count - 1; i >= 0; --i) {
        UnkGunListener_l841f60* listener = fn_710084227c(self, i);
        if (listener->Invoke(event)) {
            listener->owner = nullptr;
            RemoveAt(self->listeners, i);
        }
    }
    self->dispatching = false;

    for (UnkGunListener_l841f60* const& removed : self->pendingRemoves)
        Remove(self->listeners, removed);
    self->pendingRemoves.count = 0;

    for (UnkGunListener_l841f60* added : self->pendingAdds)
        self->listeners.PushBack(added);
    self->pendingAdds.count = 0;
}

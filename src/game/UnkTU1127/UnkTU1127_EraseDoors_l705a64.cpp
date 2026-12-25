// Unit 1127: for every handle in a list whose target is a door lock, tells the door (fn_71008d0740,
// add = false, with the owner's key) and erases the handle from the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkDoorLife_b44a2;

namespace {

// A counted reference to a weak handle.
struct UnkHandleRef_l705a64 {
    WeakHandle* handle;

    UnkHandleRef_l705a64(const UnkHandleRef_l705a64& other) : handle(nullptr) { AssignRef(&handle, other.handle); }
    ~UnkHandleRef_l705a64() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

struct UnkDoorOwner_l705a64 {
    u8 pad_0x0[0x30];
    base::global::CStrId key;  // 0x30
};

using UnkHandleRefs_l705a64 = base::global::CRntVector<UnkHandleRef_l705a64>;

// Moves the element after `index` down into the released slot at `index`.
inline void MoveNextDown(UnkHandleRefs_l705a64& handles, u64 index) {
    UnkHandleRef_l705a64* at = &handles.data[index];
    new (at) UnkHandleRef_l705a64(at[1]);
    (&handles.data[index])[1].~UnkHandleRef_l705a64();
}

inline void EraseAt(UnkHandleRefs_l705a64& handles, u32 index) {
    if (index < handles.count) {
        handles.data[index].~UnkHandleRef_l705a64();
        for (u32 i = index; i < handles.count - 1; ++i)
            MoveNextDown(handles, i);
        handles.count = handles.count - 1;
    }
}

}  // namespace

// The door list; its caller in unit 811 declares it under this name.
struct UnkTimeline_l5452b4 {
    UnkDoorOwner_l705a64* owner;    // 0x0
    UnkHandleRefs_l705a64 handles;  // 0x8
};

void fn_7100705a64(UnkTimeline_l5452b4* self) {
    UnkHandleRefs_l705a64& handles = self->handles;
    for (UnkHandleRef_l705a64* it = handles.data; handles.data + handles.count != it;) {
        WeakHandle* handle = it->handle;
        if (handle && handle->target) {
            if (UnkDoorLock* door = fn_71002af860(handle->target)) {
                fn_71008d0740(reinterpret_cast<UnkDoorLife_b44a2*>(door), false, &self->owner->key);
                u32 index = static_cast<u32>(it - handles.data);
                EraseAt(handles, index);
                it = handles.data + index;
                continue;
            }
        }
        ++it;
    }
}
